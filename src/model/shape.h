#include <memory>
#include <vector>

#include "line.h"
#include "point.h"
#include "vec2.h"

class Shape final {
    std::vector<Point*> points_;
    std::vector<Line*> lines_;

public:
    Shape() = default;

    void attach_point(Point* parent, const Vec2& point) {
        if (parent && !points_.contains(parent)) {
            parent = nullptr;
        }

        Point* new_point = new Point(&point);
        points_.push_back(new_point);

        if (parent) {
            Line* new_line = new Line(parent, new_point);
            lines_.push_back(new_line);
        }
    }

    void update(double dt) {
        // TODO: implement
    }

    ~Shape() {
        for (auto line : lines_) delete line;
        for (auto point : points_) delete point;
    }
};
