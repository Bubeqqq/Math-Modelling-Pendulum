#pragma once

#include "model/frame.hpp"
#include <utility>

class Simulator final {
private:
  Frame last_frame_;
  Frame current_frame_;
  bool have_last_frame_;

public:
  explicit Simulator(Frame frame)
      : current_frame_(std::move(frame)), have_last_frame_(false) {}

  Frame &step(const double delta_time) {
    last_frame_ = current_frame_;

    if (!have_last_frame_) {
      have_last_frame_ = true;
      return current_frame_;
    }

    // Calculations

    return current_frame_;
  }

  void update_current_frame(Frame frame) {
    current_frame_ = std::move(frame);
    have_last_frame_ = false;
  }
};