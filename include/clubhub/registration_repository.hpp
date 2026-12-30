#pragma once

#include <optional>
#include <string_view>
#include "clubhub/registration.hpp"

namespace clubhub {

class RegistrationRepository {
public:
    virtual ~RegistrationRepository() = default;
    virtual std::optional<Registration> findActive(std::string_view studentId,
                                                   int eventId) const = 0;
    virtual int countActive(int eventId) const = 0;
    virtual void save(const Registration& registration) = 0;
};

} // namespace clubhub