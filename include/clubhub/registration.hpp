// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SteavInMotion, ITC Club Hub contributors
#pragma once
#include <chrono>
#include <stdexcept>
#include <string>

namespace clubhub {

enum class RegistrationStatus { Registered, Cancelled, CheckedIn, Waitlisted };

// thrown when a business rule rejects an operation
class RegistrationError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class Registration {
public:
    Registration(int id, std::string eventId, std::string studentId,
                 std::chrono::sys_seconds registeredAt,
                 RegistrationStatus status = RegistrationStatus::Registered);

    void cancel(std::chrono::sys_seconds now,
                std::chrono::sys_seconds eventStart);
    void checkIn();

    int id() const noexcept { return id_; }
    const std::string& eventId() const noexcept { return eventId_; }
    const std::string& studentId() const noexcept { return studentId_; }
    RegistrationStatus status() const noexcept { return status_; }
    std::chrono::sys_seconds registeredAt() const noexcept {
        return registeredAt_;
    }

private:
    int id_;
    std::string eventId_;   // association Registration -- "1" Event
    std::string studentId_; // association Registration -- "1" Student
    RegistrationStatus status_;
    std::chrono::sys_seconds registeredAt_;
};

} // namespace clubhub
