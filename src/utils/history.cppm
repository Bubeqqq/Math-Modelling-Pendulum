module;

#include <optional>
#include <utility>
#include <vector>

#include "utils/macros.hpp"

export module utils.history;

import utils.ints;

export template <typename T>
class History final {
    std::vector<T> undo_stack_{};
    std::vector<T> redo_stack_{};
    usize capacity_;

public:
    explicit History(const usize capacity)
        : capacity_(capacity) {}

    GET bool can_undo() const noexcept {
        return !undo_stack_.empty();
    }

    GET bool can_redo() const noexcept {
        return !redo_stack_.empty();
    }

    void push(T state) {
        if (undo_stack_.size() >= capacity_) {
            undo_stack_.erase(undo_stack_.begin());
        }
        undo_stack_.push_back(std::move(state));
        redo_stack_.clear();
    }

    std::optional<T> undo(T current) {
        return travel(undo_stack_, redo_stack_, std::move(current));
    }

    std::optional<T> redo(T current) {
        return travel(redo_stack_, undo_stack_, std::move(current));
    }

private:
    static std::optional<T> travel(std::vector<T>& from, std::vector<T>& to, T current) {
        if (from.empty()) {
            return std::nullopt;
        }

        to.push_back(std::move(current));
        T state = std::move(from.back());
        from.pop_back();
        return state;
    }
};
