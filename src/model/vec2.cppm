module;

#include <cmath>
#include <format>
#include <string>

#include "utils/macros.hpp"

export module model.vec2;

static constexpr double EPSILON = 1.0e-6;

export struct Vec2 final {
    double x = 0.0;
    double y = 0.0;

    static constexpr Vec2 zero() noexcept { return Vec2(0.0, 0.0); }
    static constexpr Vec2 one() noexcept { return Vec2(1.0, 1.0); }
    static constexpr Vec2 up() noexcept { return Vec2(0.0, -1.0); }
    static constexpr Vec2 down() noexcept { return Vec2(0.0, 1.0); }
    static constexpr Vec2 left() noexcept { return Vec2(-1.0, 0.0); }
    static constexpr Vec2 right() noexcept { return Vec2(1.0, 0.0); }

    explicit constexpr Vec2() noexcept = default;
    explicit constexpr Vec2(const double x, const double y) noexcept : x(x), y(y) {}

    GET constexpr double length() const noexcept {
        return std::sqrt(x * x + y * y);
    }

    GET constexpr Vec2 normalized() const noexcept {
        const double len = length();
        return len > EPSILON ? Vec2(x / len, y / len) : right();
    }

    GET constexpr double dot(const Vec2& other) const noexcept {
        return x * other.x + y * other.y;
    }

    GET constexpr Vec2 rotate(const double angle) const noexcept {
        const double cos_a = std::cos(angle);
        const double sin_a = std::sin(angle);
        return Vec2(x * cos_a - y * sin_a, x * sin_a + y * cos_a);
    }

    constexpr bool operator==(const Vec2&) const noexcept = default;

    constexpr Vec2 operator+() const noexcept { return *this; }
    constexpr Vec2 operator-() const noexcept { return Vec2(-x, -y); }

    friend constexpr Vec2 operator+(Vec2 lhs, const Vec2& rhs) noexcept { return lhs += rhs; }
    friend constexpr Vec2 operator-(Vec2 lhs, const Vec2& rhs) noexcept { return lhs -= rhs; }
    friend constexpr Vec2 operator*(Vec2 lhs, const double scalar) noexcept { return lhs *= scalar; }
    friend constexpr Vec2 operator*(const double scalar, Vec2 rhs) noexcept { return rhs *= scalar; }
    friend constexpr Vec2 operator/(Vec2 lhs, const double scalar) noexcept { return lhs /= scalar; }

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

    GET std::string to_display() const {
        return std::format("({}, {})", x, y);
    }
};
