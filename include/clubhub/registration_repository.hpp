// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SteavInMotion, ITC Club Hub contributors
#pragma once
#include <optional>
#include <string>

#include "clubhub/registration.hpp"

namespace clubhub {

class RegistrationRepository {
public:
    virtual ~RegistrationRepository() = default;
    virtual std::optional<Registration> findActive(
        const std::string& studentId, const std::string& eventId) const = 0;
    virtual int countActive(const std::string& eventId) const = 0;
    virtual void save(const Registration& registration) = 0;
};

} // namespace clubhub
