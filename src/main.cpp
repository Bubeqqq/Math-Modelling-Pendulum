#include <algorithm>
#include <cmath>
#include <optional>
#include <span>
#include <vector>

import gui.layout;
import vm.pendulum;
import utils.ints;

namespace {
    class MockPendulumViewModel final : public IPendulumViewModel {
        uid next_id_ = 1;
        std::vector<PointData> points_;
        std::vector<LineData> connections_;
        std::optional<uid> selected_point_{};
        std::optional<uid> selected_connection_{};
        bool running_ = false;
        float time_ = 0.0f;

    public:
        explicit MockPendulumViewModel() {
            const auto p1 = add_point(360.0f, 150.0f);
            const auto p2 = add_point(360.0f, 350.0f);
            add_connection(p1, p2);
        }

        [[nodiscard]]
        std::span<const PointData> points() const noexcept override {
            return points_;
        }

        [[nodiscard]]
        std::span<const LineData> connections() const noexcept override {
            return connections_;
        }

        [[nodiscard]]
        std::optional<uid> selected_point_id() const noexcept override {
            return selected_point_;
        }

        [[nodiscard]]
        std::optional<uid> selected_connection_id() const noexcept override {
            return selected_connection_;
        }

        void select_point(const uid id) override {
            selected_point_ = id;
            selected_connection_.reset();
        }

        void select_connection(const uid id) override {
            selected_connection_ = id;
            selected_point_.reset();
        }

        void clear_selection() override {
            selected_point_.reset();
            selected_connection_.reset();
        }

        uid add_point(const float x, const float y) override {
            const uid id = next_id_++;
            points_.push_back(PointData{.id = id, .x = x, .y = y});
            return id;
        }

        void remove_point(const uid id) override {
            std::erase_if(points_, [id](const auto& p) { return p.id == id; });
            std::erase_if(connections_, [id](const auto& c) {
                return c.point_a_id == id || c.point_b_id == id;
            });

            if (selected_point_ == id) {
                selected_point_.reset();
            }
            if (selected_connection_.has_value()) {
                const bool exists = std::any_of(
                    connections_.begin(),
                    connections_.end(),
                    [sel = *selected_connection_](const auto& c) { return c.id == sel; }
                );
                if (!exists) {
                    selected_connection_.reset();
                }
            }
        }

        void set_point_position(const uid id, const float x, const float y) override {
            for (auto& p : points_) {
                if (p.id == id) {
                    p.x = x;
                    p.y = y;
                    break;
                }
            }
        }

        uid add_connection(const uid point_a_id, const uid point_b_id) override {
            const uid id = next_id_++;
            connections_.push_back(LineData{
                .id = id,
                .point_a_id = point_a_id,
                .point_b_id = point_b_id
            });
            return id;
        }

        void remove_connection(const uid id) override {
            std::erase_if(connections_, [id](const auto& c) { return c.id == id; });
            if (selected_connection_ == id) {
                selected_connection_.reset();
            }
        }

        [[nodiscard]] bool is_running() const noexcept override {
            return running_;
        }

        void start() override {
            running_ = true;
        }

        void stop() override {
            running_ = false;
        }

        void update(const float dt) override {
            if (!running_) {
                return;
            }
            time_ += dt;
            if (points_.size() >= 2) {
                constexpr float length = 200.0f;
                const float angle = 0.6f * std::cos(time_ * 2.5f);
                points_[1].x = points_[0].x + length * std::sin(angle);
                points_[1].y = points_[0].y + length * std::cos(angle);
            }
        }
    };
}

int main() {
    MockPendulumViewModel vm;
    main_window(vm);
    return 0;
}
