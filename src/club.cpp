// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SteavInMotion, ITC Club Hub contributors
#include "clubhub/club.hpp"

#include <stdexcept>
#include <utility>

namespace clubhub {

Club::Club(int id, std::string name, std::string description, ClubStatus status)
    : id_(id), name_(std::move(name)), description_(std::move(description)),
      status_(status) {}

void Club::approve() noexcept { status_ = ClubStatus::Approved; }

void Club::publish(const Event& e) {
    if (status_ != ClubStatus::Approved) {
        throw std::logic_error("BR-05: only approved clubs can publish events");
    }
    events_.push_back(e);
}

} // namespace clubhub
