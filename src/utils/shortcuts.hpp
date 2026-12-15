#pragma once

#define PROPERTY(type, name) \
private: \
    type name##_; \
public: \
    [[nodiscard]] constexpr type name() const noexcept { return name##_; } \
private:

#define CONST_PROPERTY(type, name) \
private: \
    const type name##_; \
public: \
    [[nodiscard]] constexpr type name() const noexcept { return name##_; } \
private:

#define CONSTEXPR_FUN(type, name, ...) \
public: \
    static constexpr type name() noexcept { return __VA_ARGS__; } \
private:
