// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SteavInMotion, ITC Club Hub contributors
#pragma once
#include <chrono>
#include <string>

#include "clubhub/event_repository.hpp"
#include "clubhub/registration_repository.hpp"

namespace clubhub {

// Declarations only: the bodies come in Sprint 1.
class RegistrationService {
public:
    RegistrationService(EventRepository& events,
                        RegistrationRepository& registrations);

    Registration registerStudent(const std::string& studentId,
                                 const std::string& eventId,
                                 std::chrono::sys_seconds now);
    void cancel(const std::string& studentId, const std::string& eventId,
                std::chrono::sys_seconds now);
    void checkIn(const std::string& studentId, const std::string& eventId);

private:
    EventRepository& events_;
    RegistrationRepository& registrations_;
};

} // namespace clubhub
