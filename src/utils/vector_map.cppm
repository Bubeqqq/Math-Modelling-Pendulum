module;

#include <initializer_list>
#include <map>
#include <utility>

#include "utils/macros.hpp"

export module utils.vector_map;

import utils.ints;

export template <typename T>
class VectorMap final {
    std::map<usize, T> map_{};
    usize next_{};

public:
    using iterator = std::map<usize, T>::iterator;
    using const_iterator = std::map<usize, T>::const_iterator;

    explicit VectorMap() = default;

    VectorMap(const std::initializer_list<T> init) {
        for (const T& item : init) {
            add(item);
        }
    }

    usize add(T value) {
        const usize idx = next_++;
        map_.emplace(idx, std::move(value));
        return idx;
    }

    GET bool contains_key(const usize idx) const {
        return map_.contains(idx);
    }

    GET bool empty() const noexcept {
        return map_.empty();
    }

    bool remove(const usize idx) {
        return map_.erase(idx) > 0;
    }

    GET T& operator[](const usize idx) { return map_.at(idx); }
    GET const T& operator[](const usize idx) const { return map_.at(idx); }

    iterator begin() noexcept { return map_.begin(); }
    iterator end() noexcept { return map_.end(); }

    GET const_iterator begin() const noexcept { return map_.begin(); }
    GET const_iterator end() const noexcept { return map_.end(); }

    GET const_iterator cbegin() const noexcept { return map_.cbegin(); }
    GET const_iterator cend() const noexcept { return map_.cend(); }
};
