#pragma once

// 1. Trivial

#define UNPACK(...) __VA_ARGS__
#define GET [[nodiscard]]

// 2. Getters & Setters

#define FIELD(type, name) \
private: \
    type name##_{};

#define CONST_FIELD(type, name) \
private: \
    const type name##_{};

#define GETTER(type, name, ...) \
public: \
    GET type name() const noexcept __VA_ARGS__ { \
        return name##_; \
    } \
private:

#define SETTER(type, name, ...) \
public: \
    void set_##name(type value) noexcept __VA_ARGS__ { \
        name##_ = value; \
    } \
private:

// 3. Properties

#define PROPERTY(type, name, ...) \
    FIELD(type, name) \
public: \
    GETTER(type, name, __VA_ARGS__) \
private:

#define CONST_PROPERTY(type, name, ...) \
    CONST_FIELD(type, name) \
public: \
    GETTER(type, name, __VA_ARGS__) \
private:

#define GET_SET_PROPERTY(type, name, ...) \
    FIELD(type, name) \
public: \
    GETTER(type, name, __VA_ARGS__) \
    SETTER(type, name, __VA_ARGS__) \
private:

// 4. Templates

#define TEMPLATE_GET_TWICE(head, body, ...) \
    GET UNPACK head __VA_ARGS__ UNPACK body \
    GET const UNPACK head const __VA_ARGS__ UNPACK body
