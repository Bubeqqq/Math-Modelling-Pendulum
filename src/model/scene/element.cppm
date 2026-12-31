module;

#include "utils/macros.hpp"

export module model.scene.element;

import utils.ints;

export enum class ElementKind { Point, Rod };

export struct ElementRef final {
    ElementKind kind;
    usize idx;

    static constexpr ElementRef point(const usize idx) noexcept { return {ElementKind::Point, idx}; }
    static constexpr ElementRef rod(const usize idx) noexcept { return {ElementKind::Rod, idx}; }

    GET constexpr bool is_point() const noexcept { return kind == ElementKind::Point; }
    GET constexpr bool is_rod() const noexcept { return kind == ElementKind::Rod; }

    constexpr bool operator==(const ElementRef&) const noexcept = default;
};
