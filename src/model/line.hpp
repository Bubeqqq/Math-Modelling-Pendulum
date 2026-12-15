#pragma once

#include "point.hpp"
#include "utils/shortcuts.hpp"
#include "vec2.hpp"
#include <vector>

class Line final {
  std::size_t p1_idx_;
  std::size_t p2_idx_;
  CONST_PROPERTY(double, target_length)
  CONST_PROPERTY(double, bounciness)

public:
  explicit constexpr Line(const std::size_t p1_idx, const std::size_t p2_idx,
       const std::vector<Point> &points, const double bounciness = 0.0)
      : p1_idx_(p1_idx), p2_idx_(p2_idx),
        target_length_(
            (points[p1_idx].position() - points[p2_idx].position()).length()),
        bounciness_(bounciness) {}

  void normalize(std::vector<Point> &points) const {
    Point &p1 = points[p1_idx_];
    Point &p2 = points[p2_idx_];

    const Vec2 offset = p2.position() - p1.position();
    const Vec2 normal = offset.normalized();
    const Vec2 excess = normal * (offset.length() - target_length_);

    const double total_inverse_mass = p1.inverse_mass() + p2.inverse_mass();
    const double p1_ratio = p1.inverse_mass() / total_inverse_mass;
    const double p2_ratio = p2.inverse_mass() / total_inverse_mass;

    p1.bounce(normal, bounciness_);
    p2.bounce(-normal, bounciness_);

    p1.add_position(-excess * p1_ratio);
    p2.add_position(excess * p2_ratio);
  }

  bool contains(const std::size_t point_idx) const {
    return p1_idx_ == point_idx || p2_idx_ == point_idx;
  }

  double get_target_length() const { return target_length_; }
  double get_bounciness() const { return bounciness_; }
  std::size_t p1_idx() const { return p1_idx_; }
  std::size_t p2_idx() const { return p2_idx_; }
};
