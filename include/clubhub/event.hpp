// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SteavInMotion, ITC Club Hub contributors
#pragma once
#include <chrono>
#include <string>

namespace clubhub {

using TimePoint = std::chrono::sys_seconds;

class Event {
public:
    Event(std::string id, std::string title, TimePoint start,
          std::string location, int capacity,
          std::string description = {}, bool approved = false);

    const std::string& id() const noexcept { return id_; }
    const std::string& title() const noexcept { return title_; }
    TimePoint start() const noexcept { return start_; }
    const std::string& location() const noexcept { return location_; }
    int capacity() const noexcept { return capacity_; }

    const std::string& description() const noexcept { return description_; }
    bool approved() const noexcept { return approved_; }

    void approve() noexcept { approved_ = true; }
    bool isInPast(std::chrono::sys_seconds now) const noexcept {
        return start_ < now;
    }

    bool hasStarted(TimePoint now) const noexcept { return start_ <= now; }

private:
    std::string id_;
    std::string title_;
    TimePoint start_;
    std::string location_;
    int capacity_;
    std::string description_;
    bool approved_;
};

TimePoint parseTimePoint(const std::string& text);
std::string formatTimePoint(TimePoint t);

} // namespace clubhub