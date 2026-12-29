#include "clubhub/registration.hpp"
#include "clubhub/registration_rules.hpp"

#include <chrono>
#include <utility>

namespace clubhub {

Registration::Registration(int id, int eventId, std::string studentId,
                           std::chrono::sys_seconds registeredAt)
    : id_(id),
      eventId_(eventId),
      studentId_(std::move(studentId)),
      registeredAt_(registeredAt) {}

void Registration::cancel(std::chrono::sys_seconds now,
                          std::chrono::sys_seconds eventStart) {
    if (eventStart - now < std::chrono::hours(24)) {
        throw RegistrationError(
            "Cannot cancel less than 24 hours before the event starts (BR-03).");
    }
    status_ = next(status_, Trigger::Cancel);
}

void Registration::checkIn() {
    status_ = next(status_, Trigger::CheckIn);
}

} // namespace clubhub
