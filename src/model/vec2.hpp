#pragma once

#include <cmath>
#include <format>

#include "utils/shortcuts.hpp"

struct Vec2 final {
    static constexpr double EPSILON = 1.0e-6;

    double x = 0.0;
    double y = 0.0;

    CONSTEXPR_FUN(Vec2, zero, {0, 0})
    CONSTEXPR_FUN(Vec2, one, {1, 1})
    CONSTEXPR_FUN(Vec2, up, {0, -1})
    CONSTEXPR_FUN(Vec2, down, {0, 1})
    CONSTEXPR_FUN(Vec2, left, {-1, 0})
    CONSTEXPR_FUN(Vec2, right, {1, 0})

public:
    explicit constexpr Vec2() noexcept = default;
    constexpr Vec2(const double x, const double y) noexcept : x(x), y(y) {}

    [[nodiscard]]
    constexpr double length() const noexcept {
        return std::sqrt(x * x + y * y);
    }

    [[nodiscard]]
    constexpr Vec2 normalized() const noexcept {
        const double len = length();
        return len > EPSILON ? Vec2{x / len, y / len} : right();
    }

    [[nodiscard]]
    constexpr double dot(const Vec2& other) const noexcept {
        return x * other.x + y * other.y;
    }

    [[nodiscard]]
    constexpr Vec2 rotate(const double angle) const noexcept {
        const double cos_a = std::cos(angle);
        const double sin_a = std::sin(angle);
        return {x * cos_a - y * sin_a, x * sin_a + y * cos_a};
    }

    [[nodiscard]] constexpr bool operator==(const Vec2&) const noexcept = default;

    [[nodiscard]] constexpr Vec2 operator+() const noexcept { return *this; }
    [[nodiscard]] constexpr Vec2 operator-() const noexcept { return {-x, -y}; }

    [[nodiscard]] friend constexpr Vec2 operator+(Vec2 lhs, const Vec2& rhs) noexcept { return lhs += rhs; }
    [[nodiscard]] friend constexpr Vec2 operator-(Vec2 lhs, const Vec2& rhs) noexcept { return lhs -= rhs; }
    [[nodiscard]] friend constexpr Vec2 operator*(Vec2 lhs, const double scalar) noexcept { return lhs *= scalar; }
    [[nodiscard]] friend constexpr Vec2 operator*(const double scalar, Vec2 rhs) noexcept { return rhs *= scalar; }
    [[nodiscard]] friend constexpr Vec2 operator/(Vec2 lhs, const double scalar) noexcept { return lhs /= scalar; }

    constexpr Vec2& operator+=(const Vec2& other) noexcept {
        x += other.x;
        y += other.y;
        return *this;
    }

    constexpr Vec2& operator-=(const Vec2& other) noexcept {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    constexpr Vec2& operator*=(const double scalar) noexcept {
        x *= scalar;
        y *= scalar;
        return *this;
    }

    constexpr Vec2& operator/=(const double scalar) noexcept {
        x /= scalar;
        y /= scalar;
        return *this;
    }

    [[nodiscard]]
    std::string to_display() const {
        return std::format("({}, {})", x, y);
    }
};
