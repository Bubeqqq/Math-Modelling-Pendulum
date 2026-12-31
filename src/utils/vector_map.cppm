module;

#include <algorithm>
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

    usize add(T value) {
        const usize idx = next_++;
        map_.emplace(idx, std::move(value));
        return idx;
    }

    GET bool contains_key(const usize idx) const {
        return map_.contains(idx);
    }

    bool remove(const usize idx) {
        return map_.erase(idx) > 0;
    }

    // Brings back the items of an earlier copy without ever handing out an id twice.
    void restore(const VectorMap& snapshot) {
        map_ = snapshot.map_;
        next_ = std::max(next_, snapshot.next_);
    }

    GET T& operator[](const usize idx) { return map_.at(idx); }
    GET const T& operator[](const usize idx) const { return map_.at(idx); }

    iterator begin() noexcept { return map_.begin(); }
    iterator end() noexcept { return map_.end(); }

    GET const_iterator begin() const noexcept { return map_.begin(); }
    GET const_iterator end() const noexcept { return map_.end(); }
};
