module;

#include "utils/macros.hpp"

export module model.element;

import utils.ints;

export enum class ElementKind {
    Point,
    Line,
};

export struct ElementRef final {
    ElementKind kind;
    usize idx;

    static constexpr ElementRef point(const usize idx) noexcept { return {ElementKind::Point, idx}; }
    static constexpr ElementRef line(const usize idx) noexcept { return {ElementKind::Line, idx}; }

    GET constexpr bool is_point() const noexcept { return kind == ElementKind::Point; }
    GET constexpr bool is_line() const noexcept { return kind == ElementKind::Line; }

    constexpr bool operator==(const ElementRef&) const noexcept = default;
};
