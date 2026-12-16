/*module;

#include <algorithm>
#include <memory>
#include <vector>

export module model.shape;

import model.vec2;
import model.point;
import model.line;

export class Shape final {
    std::vector<std::unique_ptr<Point>> points_;
    std::vector<std::unique_ptr<Line>> lines_;

public:
    explicit Shape() = default;

    Point* attach_point(Point* parent, const Vec2& point) {
        points_.push_back(std::make_unique<Point>(point));
        Point* new_point_ptr = points_.back().get();

        if (parent && std::ranges::contains(points_, parent, &std::unique_ptr<Point>::get)) {
            lines_.push_back(std::make_unique<Line>(*parent, *new_point_ptr));
        }

        return new_point_ptr;
    }

    /*
     * TODO:
     * Zaimplementuj konstruktor kopiujący. Według Gemini, obecnie kopiowanie jest niemożliwe,
     * więc trzeba coś zrobić, żeby dało się zrobić głęboką kopię. Wtedy wskaźniki przestaną
     * wskazywać na stare obiekty przy kopiowaniu.
     *
     * Zmieniłem te indeksy z powrotem na adresy w pamięci, bo skomplikowałoby to kod w Shape,
     * a chciałem, żeby to się mogło skompilować.
     */
//};


export module model.shape;