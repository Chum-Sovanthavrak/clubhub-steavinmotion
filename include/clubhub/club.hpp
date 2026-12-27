// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SteavInMotion, ITC Club Hub contributors
#pragma once
#include <string>
#include <vector>

#include "clubhub/event.hpp"

namespace clubhub {

enum class ClubStatus { Pending, Approved, Rejected };

class Club {
public:
    Club(int id, std::string name, std::string description,
         ClubStatus status = ClubStatus::Pending);

    void approve() noexcept;
    // throws std::logic_error unless the club is Approved (BR-05)
    void publish(const Event& e);

    int id() const noexcept { return id_; }
    const std::string& name() const noexcept { return name_; }
    const std::string& description() const noexcept { return description_; }
    ClubStatus status() const noexcept { return status_; }
    const std::vector<Event>& events() const noexcept { return events_; }

private:
    int id_;
    std::string name_;
    std::string description_;
    ClubStatus status_;
    std::vector<Event> events_; // composition Club "1" *-- "0..*" Event
};

} // namespace clubhub
