#pragma once

#include "line.hpp"
#include "model/vec2.hpp"
#include "point.hpp"
#include <cstddef>
#include <utility>
#include <vector>

namespace model {
  class Frame final {
  private:
    std::vector<Point> points_;
    std::vector<Line> lines_;

  public:
    Frame() = default;

    Frame(std::vector<Point> points, std::vector<Line> lines)
        : points_(std::move(points)), lines_(std::move(lines)) {}

    Frame(const Frame &) = default;
    Frame(Frame &&) noexcept = default;
    Frame &operator=(Frame &&) noexcept = default;

    Frame &operator=(const Frame &other) {
      if (this != &other) {
        Frame copy(other);
        points_.swap(copy.points_);
        lines_.swap(copy.lines_);
      }
      return *this;
    }

    std::size_t add_point(const Vec2 &position, const double inverse_mass = 0.0) {
      points_.emplace_back(position, inverse_mass);
      return points_.size() - 1;
    }

    std::size_t add_point(const double x, const double y,
                          const double inverse_mass = 0.0) {
      points_.emplace_back(Vec2(x, y), inverse_mass);
      return points_.size() - 1;
    }

    std::size_t add_point(const Vec2 &position, const Vec2 &velocity,
                          const double inverse_mass = 0.0) {
      points_.emplace_back(position, velocity, inverse_mass);
      return points_.size() - 1;
    }

    void add_line(const std::size_t p1_idx, const std::size_t p2_idx,
                  const double bounciness = 0.0) {
      lines_.emplace_back(p1_idx, p2_idx, points_, bounciness);
    }

    Point &point(const std::size_t idx) { return points_[idx]; }
    const Point &point(const std::size_t idx) const { return points_[idx]; }

    std::vector<Line *> get_lines_with_point(const std::size_t point_idx) {
      std::vector<Line *> result;
      for (Line &line : lines_) {
        if (line.contains(point_idx)) {
          result.push_back(&line);
        }
      }
      return result;
    }

    template <typename Func>
    void for_each_point(const Frame &other, Func &&func) {
      for (std::size_t i = 0; i < points_.size(); i++) {
        func(points_[i], other.points_[i]);
      }
    }

    template <typename Func>
    void for_each_line(Func &&func) {
      for (std::size_t i = 0; i < lines_.size(); i++) {
        func(lines_[i]);
      }
    }

    template <typename Func>
    void for_each_pair_of_points(Func &&func) {
      for (std::size_t i = 0; i < points_.size(); i++) {
        for (std::size_t j = 0; j < points_.size(); j++) {
          func(points_[i], points_[j]);
        }
      }
    }

    template <typename Func>
    void for_each_pair_of_point_and_line(Func &&func) {
      for (std::size_t i = 0; i < points_.size(); i++) {
        for (std::size_t j = 0; j < lines_.size(); j++) {
          func(points_[i], lines_[j]);
        }
      }
    }
  };
}