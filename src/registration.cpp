// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SteavInMotion, ITC Club Hub contributors
#include "clubhub/registration.hpp"

#include <utility>

#include "clubhub/CancellationPolicy.hpp"

namespace clubhub {

Registration::Registration(int id, std::string eventId, std::string studentId,
                           std::chrono::sys_seconds registeredAt,
                           RegistrationStatus status)
    : id_(id), eventId_(std::move(eventId)), studentId_(std::move(studentId)),
      status_(status), registeredAt_(registeredAt) {}

void Registration::cancel(std::chrono::sys_seconds now,
                          std::chrono::sys_seconds eventStart) {
    if (status_ != RegistrationStatus::Registered &&
        status_ != RegistrationStatus::Waitlisted) {
        throw RegistrationError("this registration cannot be cancelled");
    }
    if (!canCancel(now, eventStart)) {
        throw RegistrationError("cancellation closes 24 h before the start");
    }
    status_ = RegistrationStatus::Cancelled;
}

void Registration::checkIn() {
    if (status_ != RegistrationStatus::Registered) {
        throw RegistrationError("only a Registered student can check in");
    }
    status_ = RegistrationStatus::CheckedIn;
}

} // namespace clubhub
