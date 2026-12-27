// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SteavInMotion, ITC Club Hub contributors
#pragma once
#include <optional>
#include <string>

#include "clubhub/event.hpp"

namespace clubhub {

class EventRepository {
public:
    virtual ~EventRepository() = default;
    virtual std::optional<Event> findById(const std::string& eventId) const = 0;
};

} // namespace clubhub
