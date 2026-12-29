#pragma once

#include <chrono>
#include <string_view>
#include "clubhub/event_repository.hpp"
#include "clubhub/registration.hpp"
#include "clubhub/registration_repository.hpp"

namespace clubhub {

class RegistrationService {
public:
    RegistrationService(EventRepository& events,
                        RegistrationRepository& registrations);

    Registration registerStudent(std::string_view studentId,
                                 int eventId,
                                 std::chrono::sys_seconds now);

private:
    EventRepository& events_;
    RegistrationRepository& registrations_;
};

} // namespace clubhub