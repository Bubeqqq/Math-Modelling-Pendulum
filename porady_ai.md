Aktualna lista

1. Verlet nie uwzględnia zmian dt

Kod w simulator_impl.cppm:63-69 przy kroku h = dt / K_SUBSTEPS robi tak:
Vec2 d = (x - x_prev) * air_resistance;   // przesunięcie z POPRZEDNIEGO podkroku
clamp(|d| <= MAX_MOVEMENT);               // limit 2 px na podkrok
x += d + G * h * h * down;

Prędkość jest tu zapisana tylko pośrednio, jako przesunięcie d = x - x_prev, czyli v · h_prev. Ten zapis jest poprawny tylko wtedy, gdy każdy podkrok trwa tyle samo. Tymczasem dt to rzeczywisty czas klatki, który zmienia się co klatkę, więc h też się zmienia. Wynikają z tego trzy problemy.

a) Zmiana dt zmienia prędkość. Przesunięcie d zostaje takie samo, a zmienia się czas, w którym punkt je pokonuje.
- Przy 60 FPS h = 1/480 s. Punkt przesuwa się o 1 px na podkrok, czyli leci 480 px/s.
- Jeśli klatka spadnie do 30 FPS, h = 1/240 s. Punkt nadal przesuwa się o 1 px na podkrok, czyli leci już 240 px/s. Prędkość spadła o połowę bez żadnej przyczyny fizycznej.
- Gdy dt maleje, dzieje się odwrotnie i prędkość rośnie. który zmienia się co klatkę, więc h też się zmienia. Wynikają z tego trzy problemy.

a) Zmiana dt zmienia prędkość. Przesunięcie d zostaje takie samo, a zmienia się czas, w którym punkt je pokonuje.
- Przy 60 FPS h = 1/480 s. Punkt przesuwa się o 1 px na podkrok, czyli leci 480 px/s.
 zatrzymuje ruchu. Grawitacja G·h² znika, ale d zostaje, a tłumienie exp(0) = 1 przestaje działać. Punkt sunie dalej po prostej, o to samo przesunięcie w każdym z 8 podkroków, bez końca. Dziś pauzę obsługuje enabled, więc nie widać tego problemu. Wróci on przy zwolnionym tempie (dt · speed z małym speed) albo przy pierwszej klatce z dt ≈ 0.

c) MAX_MOVEMENT jest liczony w pikselach na podkrok. Maksymalna prędkość wynosi więc 2 / h = 16 / dt i zależy od FPS, a przy włączonym v-sync od odświeżania monitora:

┌─────┬───────────┬─────────────────────────────────────────────────────────────────────────────────────┐
│ FPS │   v_max   │ najdłuższe wahadło puszczone z poziomu, które nie jest przycinane (L = v_max² / 2G) │
├─────┼───────────┼─────────────────────────────────────────────────────────────────────────────────────┤
│ 30  │ 480 px/s  │ ~117 px                                                                             │
├─────┼───────────┼─────────────────────────────────────────────────────────────────────────────────────┤
─────┴─────────────────────────────────────────────────────────────────────────────────────┘

To samo wahadło o długości 200 px działa poprawnie na monitorze 60 Hz, a przy 30 FPS jest przycinane: traci energię w dolnym punkcie i wychyla się coraz mniej.

Możliwe poprawki:
- A. Stały krok z akumulatorem (polecam). Fizyka zawsze liczy ze stałym h, np. 1/480 s. Czas klatki trafia do akumulatora, a symulator wykonuje tyle kroków, ile się w nim mieści, z górnym limitem kroków na klatkę, żeby uniknąć spirali zacięć. Wtedy Verlet jest poprawny z definicji, dt = 0 oznacza zero kroków (prawdziwa pauza), MAX_MOVEMENT staje się stałym limitem prędkości, a wynik nie zależy od FPS. Kosztem jest kilka linii w update i pole akumulatora.
 korekcją czasu. Trzeba zapamiętać h_prev, przeskalować przesunięcie przez d *= h / h_prev i zastąpić limit przez MAX_SPEED · h. Wymaga to osobnej obsługi dt = 0, bo w następnej klatce h_prev = 0 daje dzielenie przez zero. Korekcja jest też tylko przybliżona przy dużych skokach dt.

TODO

- god object w SimulatorImpl;
- show_window to zaślepka, main nie buduje sceny, a run_window nie jest nigdzie podpięte;
- point_grab_idx/line_grab_idx to zaznaczenie w edytorze, ale nie ma jeszcze GUI, które by je wykorzystywało;
- sprawdzanie duplikatów linii w add_line;
- kilka okien naraz: konteksty ImGui i v-sync;
- brak testów.

Jeśli chcesz, mogę wprowadzić wariant A dla punktu 1.
