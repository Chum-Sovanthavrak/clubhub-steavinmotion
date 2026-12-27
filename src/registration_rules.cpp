// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SteavInMotion, ITC Club Hub contributors
#include "clubhub/registration_rules.hpp"

#include <string>

namespace clubhub {

std::string_view toString(RegistrationStatus s) {
    using enum RegistrationStatus;
    switch (s) {
    case Registered: return "Registered";
    case Cancelled:  return "Cancelled";
    case CheckedIn:  return "CheckedIn";
    case Waitlisted: return "Waitlisted";
    }
    return "Unknown";
}

RegistrationStatus next(RegistrationStatus from, Trigger t) {
    using enum RegistrationStatus;
    switch (from) {
    case Registered:
        if (t == Trigger::Cancel) return Cancelled;
        if (t == Trigger::CheckIn) return CheckedIn;
        break;
    case Waitlisted:
        if (t == Trigger::SeatFreed) return Registered;
        if (t == Trigger::Cancel) return Cancelled;
        break;
    case Cancelled:
    case CheckedIn:
        break;
    }
    throw IllegalTransition("illegal transition from " +
                            std::string(toString(from)));
}

} // namespace clubhub
