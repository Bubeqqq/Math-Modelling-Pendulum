#include <format>
#include <cmath>

static constexpr double EPSILON = 1.0e-6;

struct Vec2 final {
    double x, y;

    constexpr Vec2(double x, double y) : x(x), y(y) {}
    constexpr Vec2() : Vec2(0.0, 0.0) {}

    static constexpr Vec2 up() noexcept { return {0.0, -1.0}; }
    static constexpr Vec2 down() noexcept { return {0.0, 1.0}; }
    static constexpr Vec2 left() noexcept { return {-1.0, 0.0}; }
    static constexpr Vec2 right() noexcept { return {1.0, 0.0}; }
    static constexpr Vec2 zero() noexcept { return {0.0, 0.0}; }
    static constexpr Vec2 one() noexcept { return {1.0, 1.0}; }

    constexpr double length() const {
        return std::sqrt(x * x + y * y);
    }

    constexpr Vec2 normalized() const {
        double len = length();
        return len > EPSILON ? Vec2{x / len, y / len} : right();
    }

    constexpr double dot(const Vec2& other) const {
        return x * other.x + y * other.y;
    }

    constexpr Vec2 rotate(double angle) const {
        double cos_a = std::cos(angle);
        double sin_a = std::sin(angle);
        return Vec2{x * cos_a - y * sin_a, x * sin_a + y * cos_a};
    }

    // --- Negation ---

    constexpr friend Vec2 operator-(const Vec2& self) {
        return Vec2{-self.x, -self.y};
    }

    // --- Addition ---

    constexpr Vec2& operator+=(const Vec2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    constexpr friend Vec2 operator+(const Vec2& self, const Vec2& other) {
        return Vec2(self) += other;
    }

    // --- Subtraction ---

    constexpr Vec2& operator-=(const Vec2& other) {
        return *this += -other;
    }

    constexpr friend Vec2 operator-(const Vec2& self, const Vec2& other) {
        return self + -other;
    }

    // --- Scalar Multiplication ---

    constexpr Vec2& operator*=(double scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }

    constexpr friend Vec2 operator*(double scalar, const Vec2& self) {
        return Vec2(self) *= scalar;
    }

    constexpr friend Vec2 operator*(const Vec2& self, double scalar) {
        return Vec2(self) *= scalar;
    }

    // --- Scalar Division ---

    constexpr Vec2& operator/=(double scalar) {
        x /= scalar;
        y /= scalar;
        return *this;
    }

    constexpr friend Vec2 operator/(const Vec2& self, double scalar) {
        return Vec2(self) /= scalar;
    }

    // --- Comparison ---

    constexpr bool operator==(const Vec2& other) const {
        return x == other.x && y == other.y;
    }
};

template <>
struct std::formatter<Vec2> {
    constexpr auto parse(std::format_parse_context& ctx) {
        return ctx.begin();
    }

    auto format(const Vec2& v, std::format_context& ctx) const {
        return std::format_to(ctx.out(), "({}, {})", v.x, v.y);
    }
};
