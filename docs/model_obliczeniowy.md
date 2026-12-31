# Model obliczeniowy symulatora

Symulacja liczy wyłącznie punkty materialne połączone sztywnymi prętami. Ruch jest całkowany metodą velocity Verlet, a pręty i kontakty to więzy SHAKE/RATTLE rozwiązywane metodą Gaussa–Seidla. Kolizje są niesprężyste i bez tarcia. Opis odpowiada aktualnemu stanowi kodu.

## 1. Stan symulacji

Scena to tylko punkty i pręty: nie ma ciał sztywnych ani kształtów. Jednostki SI (m, kg, s), oś y skierowana w górę.

- **Punkt**: pozycja `x`, prędkość `v`, masa `m ≥ 1e-6 kg` i flaga „stały”. Masa odwrotna `w = 1/m`, a dla punktu stałego `w = 0`. Każda korekta dzieli się między punkty proporcjonalnie do `w`, więc żaden więz nie przesunie punktu stałego.
- **Pręt**: dwa id punktów i długość docelowa `L ≥ 2r + 1e-6 m` (`Rod::MIN_LENGTH`). Krótszy pręt kazałby końcom nachodzić na siebie, czyli walczyłby z kontaktem punkt–punkt. Jest sztywny w obie strony (to nie lina) i nie ma masy. Jego szerokość liczy się tylko w kontakcie punkt–pręt.
- **Parametry** (`SimulationParams`, wartości domyślne w `data/params`, zmieniane w panelu):
  - tłumienie `k = 0.1 1/s`,
  - `g = 9.81 m/s²` w kierunku −y.
- **Wymiary stałe**: promień punktu `r = 0.08 m` (`Point::RADIUS`) i szerokość pręta `0.03 m` (`Rod::WIDTH`). Nie da się ich zmienić z interfejsu. Wpływają na kontakty, picking i rysowanie.
- **Odległości kontaktu**:
  - punkt–punkt: `d_pp = 2r = 0.16 m`,
  - punkt–pręt: `d_pr = r + szerokość/2 = 0.095 m`.
- **Energia i pęd** (`model/dynamics/mechanics`) są liczone tylko z punktów ruchomych. Energia potencjalna to `Ep = m·g·y`, liczona od `y = 0`. Obie wielkości służą tylko do wyświetlania, solver ich nie używa.

## 2. Od klatki do ticku

Zegar (`service/simulation_clock`) zamienia czas klatki na całkowitą liczbę ticków o stałym `dt = 1/TPS`. Domyślnie TPS = 480, czyli `dt = 2.083 ms`.

1. Czas klatki jest obcinany do 0.1 s, mnożony przez `speed` i dodawany do akumulatora.
2. Liczba należnych ticków to `floor(akumulator / dt + 1e-6)`. Tolerancja `1e-6` zapobiega zgubieniu ticka przez błąd zaokrąglenia.
3. Ticki są wykonywane po kolei, dopóki nie minie 12 ms czasu rzeczywistego.
4. Jeśli wykonano wszystkie ticki, reszta akumulatora czeka na następną klatkę. Jeśli nie, akumulator jest zerowany i zaległy czas przepada. Symulacja wtedy zwalnia (rzeczywisty Speed spada poniżej docelowego) zamiast w nieskończoność nadrabiać zaległości.

Dwie konsekwencje:
- Cel przeciągania jest pobierany raz na klatkę i jest taki sam we wszystkich jej tickach.
- Liczba ticków zależy od czasu rzeczywistego, więc przebieg interaktywny nie jest powtarzalny. Sam tick jest natomiast deterministyczny.

## 3. Tick: podkroki i połówkowanie

Tick o długości `dt` jest dzielony na `n` równych podkroków. Podkrok, który nie zbiegł, może zostać powtórzony jako dwie połówki.

### Liczba podkroków (`model/stepping/substeps`)

Liczba podkroków jest wyznaczana raz, na początku ticku:

```
n = clamp( ceil( (v_max·dt + |g|·dt²) / (0.5 · min(d_pp, d_pr)) ), 1, 32 )
```

`v_max` to największa prędkość punktu ruchomego albo szybkość ciągnięcia `ω·|T − x|` (sekcja 8), jeśli jest większa. Chodzi o to, żeby w jednym podkroku żaden punkt nie przebył więcej niż połowy odległości kontaktu, czyli 0.0475 m przy wartościach domyślnych. Większy skok mógłby przeskoczyć kontakt.

| TPS | 1 podkrok wystarcza do | 32 podkroki wystarczają do |
|---|---|---|
| 480 | ok. 22.8 m/s | ok. 730 m/s |
| 60 | ok. 2.7 m/s | ok. 91 m/s |

Powyżej górnej granicy punkt może przeskoczyć kontakt (tunelowanie).

### Połówkowanie (`model/stepping/step_scheduler`)

Dla każdego podkroku działa rekurencja:

1. Zapamiętaj `x` i `v` wszystkich punktów, wykonaj krok i odczytaj błąd `e`. Jest to największy względny błąd położeń z ostatniego przebiegu solvera.
2. Jeśli `e < 3e-3` (krok zbieżny) albo `e` nie jest mniejszy od błędu kroku nadrzędnego, przyjmij wynik.
3. W przeciwnym razie zapamiętaj ten wynik, przywróć stan sprzed kroku i wykonaj dwa kroki `dt/2`. Każdy z nich przechodzi tę samą rekurencję, a jako błąd kroku nadrzędnego dostaje `e`.
4. Błąd połówek to większy z błędów obu połówek. Jeśli jest mniejszy od `e`, przyjmij połówki. Inaczej przywróć wynik pełnego kroku.

Rekurencja ma najwyżej 4 poziomy, więc najmniejszy krok to 1/16 podkroku. Na czwartym poziomie krok jest przyjmowany bez sprawdzania.

## 4. Jeden krok

Każdy krok (`Stepper::step`) wykonuje dokładnie tę sekwencję:

1. **`StepStart`**: zapamiętuje pozycję `x0` każdego punktu (lista uporządkowana po id).
2. **Sprężyna przeciągania**, tylko gdy ciągnięty jest punkt ruchomy: ustala nową prędkość tego punktu (sekcja 8).
3. **Ruch** (`integrator::move_points`), dla każdego punktu ruchomego:
   ```
   v ← v·e^(−k·dt) + ½·g·dt·(0, −1)
   x ← x + v·dt
   ```
   Punkty stałe dostają `v ← 0` i się nie ruszają.
4. **Przesunięcie kotwicy**, tylko gdy ciągnięty jest punkt stały (sekcja 8).
5. **Wyszukanie par kontaktowych** na pozycjach po ruchu (`ContactPairs`). Pary pozostają takie same do końca kroku.
6. **Lista więzów**: wszystkie pręty oraz znalezione pary.
7. **Solver położeń** (Gauss–Seidel), który zwraca błąd `e`.
8. **Prędkości z przesunięcia** (`integrator::update_velocities`):
   - krok zbieżny (`e < 3e-3`): `v ← (x − x0)/dt + ½·g·dt·(0, −1)`,
   - krok niezbieżny: `v ← v + ½·g·dt·(0, −1)`, gdzie `v` pochodzi z punktu 3; korekty położeń nie przechodzą do prędkości,
   - punkty stałe zawsze: `v ← (x − x0)/dt`, czyli zero, chyba że kotwica jest przeciągana.
9. **Solver prędkości.**

Punkty 3 i 8 razem tworzą velocity Verlet: dwie połówki grawitacji otaczają ruch. W punkcie 8 prędkość wynika z faktycznego przesunięcia, więc zawiera już wszystkie korekty położeń z punktu 7. Na tym polega RATTLE: więzy działają na położenia, a prędkość jest z nimi spójna.

Gałąź niezbieżna istnieje, bo przy niespełnionych więzach korekta bywa duża i niefizyczna. Zamieniona na prędkość wystrzeliłaby punkty.

## 5. Pręty: SHAKE i RATTLE

Oznaczenia dla pręta o końcach 1 i 2:
- `r = x2 − x1`: bieżący wektor pręta,
- `s = x2(0) − x1(0)`: kierunek pręta z początku kroku,
- `W = w1 + w2`.

Pręt z dwoma stałymi końcami (`W = 0`) jest pomijany.

### Położenia (`RodConstraint::correct_position`)

Zwracany błąd to `|‖r‖ − L| / L`, zmierzony przed korektą.

- **SHAKE**, gdy pręt obrócił się w tym kroku o mniej niż 60° (`r·s > 0.5·‖r‖·‖s‖`). Korekta działa wzdłuż `s`:
  ```
  λ  = (r·r − L²) / (2·W·(r·s))
  x1 += λ·w1·s
  x2 −= λ·w2·s
  ```
  To linearyzacja równania `‖r − λ·W·s‖² = L²`, więc jedna korekta nie trafia dokładnie i Gauss–Seidel ją powtarza. Korekta wzdłuż kierunku z początku kroku nie działa prostopadle do pręta, więc nie dodaje energii obrotu. Dlatego energia wahadła pozostaje stabilna.
- **Korekta wzdłuż bieżącego kierunku**, gdy pręt obrócił się o 60° lub więcej. Kierunek `s` przestaje wtedy mieć sens, więc punkty są rozsuwane wzdłuż `r/‖r‖` o `‖r‖ − L`, w proporcjach `w1/W` i `w2/W`.

### Prędkości (`RodConstraint::correct_velocity`, RATTLE)

Kierunek `n = r/‖r‖` jest liczony na bieżących pozycjach. Usuwana jest cała względna prędkość wzdłuż pręta:

```
u   = (v2 − v1)·n
v1 += u·(w1/W)·n
v2 −= u·(w2/W)·n
```

Pręt działa w obie strony: usuwa zarówno rozsuwanie, jak i zbliżanie końców. Zwracana wartość to `|u|` w m/s. Podział przez masy odwrotne zachowuje pęd pary.

## 6. Kontakty

Kontakty działają tylko przy nakładaniu się i zbliżaniu. Nigdy nie przyciągają.

### Wyszukiwanie par (`model/collision/contact_pairs`, raz na krok, po ruchu)

- **Zasięg** = odległość kontaktu + margines. Margines to `2·(największe przesunięcie punktu od x0 w tym kroku) + 0.5·d_pp`. Pokrywa ruch punktów wywołany korektami. Para spoza zasięgu nie jest sprawdzana aż do następnego kroku.
- **Siatka haszowana** (`model/collision/spatial_hash`) ma komórki o boku równym większemu z dwóch zasięgów.
  - Punkt trafia do komórki, w której leży.
  - Pręt jest próbkowany co pół komórki i trafia do każdej komórki, przez którą przechodzi.
  - Kandydaci pochodzą z 3×3 komórek wokół punktu, a potem przechodzą dokładny test odległości.
- **Punkt–punkt**: każda para pojawia się raz (id rosnąco). Pary połączone prętem też są sprawdzane; konfliktu nie ma, bo pręt jest zawsze dłuższy niż `2r`.
- **Punkt–pręt**: pomijane są pręty, których końcem jest sam punkt.
- **Pręt–pręt**: taki kontakt nie istnieje.

### Punkt–punkt (`PointPointContact`)

- **Położenia**, tylko gdy odległość < `d_pp`. Punkty są rozsuwane wzdłuż łączącej je linii o `d_pp − odległość`, w proporcjach `w1/W` i `w2/W`. Punkty pokrywające się (odległość ≤ 1e-6) są rozsuwane wzdłuż osi +x. Zwracany błąd to nałożenie podzielone przez `d_pp`.
- **Prędkości**, tylko gdy odległość ≤ `d_pp·(1 + 3e-3)` i punkty się zbliżają. Usuwana jest cała względna prędkość wzdłuż linii łączącej. Strefa dotyku jest o tolerancję większa od `d_pp`, bo solver położeń może zostawić punkty do 0.3% od siebie.

### Punkt–pręt (`PointRodContact`)

Najbliższy punkt pręta to `Q = x1 + t·(x2 − x1)`, gdzie `t` jest obcięte do [0, 1]. Przy końcach pręt zachowuje się więc jak zaokrąglony. Normalna `n` biegnie od `Q` do punktu; gdy punkt leży dokładnie na pręcie, jest prostopadła do pręta. Waga podziału korekty:

```
Wc = w_p + (1−t)²·w1 + t²·w2
```

- **Położenia**, gdy odległość < `d_pr`. Impuls `P = (d_pr − odległość)/Wc · n` jest rozdzielany tak:
  ```
  x_p += w_p·P
  x1  −= (1−t)·w1·P
  x2  −= t·w2·P
  ```
  W liniowym przybliżeniu daje to dokładne rozsunięcie w punkcie styku, a koniec bliższy styku przejmuje większą część korekty.
- **Prędkości**, gdy odległość ≤ `d_pr·(1 + 3e-3)`. Prędkość pręta w punkcie `Q` to `v_Q = (1−t)·v1 + t·v2`. Jeśli punkt się zbliża (`u = −(v_p − v_Q)·n > 0`), stosowany jest ten sam podział z impulsem `u/Wc`.

W obu typach kontaktu nie ma tarcia (prędkość styczna zostaje nietknięta) ani odbicia. Zderzenie jest więc w kierunku normalnym całkowicie niesprężyste.

## 7. Solver: kolejność i zbieżność

Solver działa metodą Gaussa–Seidla: poprawia więzy po kolei, a każdy następny widzi już wynik poprzedniego. W jednym przebiegu kolejność jest stała:
1. wszystkie pręty (po id),
2. pary punkt–punkt,
3. pary punkt–pręt.

**Położenia**: najwyżej 500 przebiegów. Po każdym przebiegu `e` to największy z błędów względnych zmierzonych przed korektą. Pętla kończy się, gdy `e < 3e-3`. Od `e` zależą wzór na prędkość w kroku (sekcja 4, punkt 8) i połówkowanie (sekcja 3).

**Prędkości**: najwyżej 500 przebiegów. Pętla kończy się, gdy największa prędkość usunięta w przebiegu jest mniejsza niż 3e-3 m/s. Wynik nie jest nigdzie używany, więc po 500 przebiegach zostaje stan, jaki jest.

Konsekwencje:
- Kontakty są poprawiane po prętach, więc w każdym przebiegu ostatnie słowo mają kontakty.
- Więzy sprzeczne ze sobą nigdy nie zbiegną: każdy przebieg kończy się tym samym błędem, więc solver wykonuje pełne 500 przebiegów, krok idzie gałęzią niezbieżną, a połówkowanie schodzi do 1/16. Najczęstszy przypadek, pręt krótszy niż `2r` i kontakt jego końców, nie występuje dzięki minimalnej długości pręta.
- Długie łańcuchy i duże różnice mas zbiegają wolno, bo jeden przebieg przenosi korektę mniej więcej o jeden pręt dalej. To jest główny koszt CPU.
- `e` jest mierzone przed korektą w ostatnim przebiegu, więc stan końcowy jest co najmniej tak dobry, jak wskazuje `e`.

## 8. Przeciąganie w trakcie symulacji

Cel `T` to pozycja kursora plus przesunięcie zapamiętane w chwili chwycenia. Szybkość przyciągania `ω = 30 1/s` (`pull_rate_per_s`).

### Punkt ruchomy

Przed ruchem (sekcja 4, punkt 2) działa niejawna, krytycznie tłumiona sprężyna, która zmienia prędkość punktu:

```
v ← (v + ω²·dt·(T − x)) / (1 + 2·ω·dt + ω²·dt²)
```

- To dokładny wzór niejawnego Eulera dla równania `x'' = ω²·(T − x) − 2·ω·x'`. Jest stabilny dla każdego `dt` i nie przestrzeliwuje celu.
- Wzór nie zależy od masy: punkt dostaje przyspieszenie, a nie siłę. Jeśli lekki punkt ciągnie ciężki łańcuch, więzy rozkładają korekty przez masy i łańcuch go przytrzymuje.
- Bezpośrednie ustawianie pozycji nie jest stosowane, bo przy napiętych prętach kursor mógłby dodawać energię bez ograniczenia.

### Punkt stały (kotwica)

Po ruchu (sekcja 4, punkt 4) kotwica przesuwa się w stronę celu:

```
x ← x + (1 − e^(−ω·dt))·(T − x)
```

Kotwica dochodzi do celu wykładniczo, ze stałą czasową `1/ω ≈ 33 ms`. Ma `w = 0`, więc pręty i kontakty jej nie przesuwają. Jej prędkość z kroku 8 (przesunięcie/dt) trafia do solvera prędkości, dzięki czemu ruch kotwicy przekazuje pęd reszcie układu.

### Symulacja zatrzymana lub wstrzymana

Punkt jest przestawiany bezpośrednio, a jego pręty dopasowują długość. To edycja sceny, a nie fizyka.

## 9. Właściwości i ograniczenia

Co model zachowuje:
- Bez kontaktów i tłumienia energia jest zachowana z dokładnością do szumu. Łańcuch bez przeciągania trzyma 426.4 J przez 8 s, zarówno przy 60, jak i przy 480 TPS.
- Każda korekta pary dzieli się przez masy odwrotne, więc pęd pary jest zachowany, o ile nie bierze w niej udziału punkt stały.

Gdzie znika energia, zgodnie z założeniami:
- tłumienie `e^(−k·dt)` w każdym kroku, niezależne od TPS,
- zderzenia całkowicie niesprężyste; podwójne wahadło przy uderzeniu punktów spada z 77.5 do 65.8 J (60 TPS),
- krok niezbieżny, w którym korekty położeń nie przechodzą do prędkości.

Ograniczenia obecnej logiki:
- Nie ma kolizji pręt–pręt. Dwa pręty przechodzą przez siebie, jeśli żaden z ich końców nie dotknie drugiego pręta.
- Pary kontaktowe są ustalane raz na krok. Kontakt, który powstanie w trakcie korekt poza marginesem, zostanie obsłużony dopiero w następnym kroku.
- Liczba podkroków wynika z prędkości na początku ticku. Nagłe przyspieszenie w trakcie ticku jej nie zwiększa.
- Cel przeciągania jest stały w obrębie jednej klatki.
- Solver prędkości nie sygnalizuje braku zbieżności.
- Tłumienie jest liniowe względem `v` i działa też na ruch wzdłuż więzów. To nie jest model oporu powietrza, który rośnie z `v²`.

## 10. Stałe i limity

| Stała | Wartość | Gdzie | Rola |
|---|---|---|---|
| `max_solver_iterations` | 500 | `data/params` | limit przebiegów Gaussa–Seidla, osobno dla położeń i prędkości |
| `position_tolerance_ratio` | 3e-3 | `data/params` | zbieżność położeń (błąd względny) i strefa dotyku `d·(1 + tol)` |
| `velocity_tolerance_mps` | 3e-3 m/s | `data/params` | zbieżność prędkości |
| `shake_min_alignment_cos` | 0.5 | `data/params` | granica 60° między SHAKE a korektą wzdłuż bieżącego kierunku |
| `max_step_travel_to_contact_ratio` | 0.5 | `data/params` | droga w podkroku ≤ 0.5 · min(d_pp, d_pr) |
| `max_substeps` | 32 | `data/params` | górny limit podkroków na tick |
| `max_step_halvings` | 4 | `data/params` | głębokość połówkowania, najmniejszy krok = 1/16 |
| `pull_rate_per_s` | 30 1/s | `data/params` | sztywność sprężyny przeciągania i stała czasowa kotwicy |
| `ticks_per_second` | 480 | `data/params` | `dt` ticku |
| `damping` | 0.1 1/s | `data/params` | tłumienie `e^(−k·dt)` |
| `gravity` | 9.81 m/s² | `data/params` | grawitacja w kierunku −y |
| `Point::RADIUS` | 0.08 m | `model/scene/point` | `d_pp = 2r`, `d_pr = r + szerokość/2` |
| `Rod::WIDTH` | 0.03 m | `model/scene/rod` | `d_pr` |
| `Rod::MIN_LENGTH` | 2r + 1e-6 m | `model/scene/rod` | minimalna długość docelowa pręta |
| `MAX_FRAME_TIME` | 0.1 s | `service/simulation_clock` | górna granica czasu jednej klatki |
| `MAX_SIMULATION_TIME_PER_FRAME` | 12 ms | `service/simulation_clock` | budżet czasu rzeczywistego na ticki w klatce |
| `TICK_ROUNDING_TOLERANCE` | 1e-6 | `service/simulation_clock` | ochrona przed zgubieniem ticka przez zaokrąglenie |
| `EPSILON` | 1e-6 | `utils/epsilon` | minimalna masa, zapas w `Rod::MIN_LENGTH`, próg zdegenerowanych kierunków |
