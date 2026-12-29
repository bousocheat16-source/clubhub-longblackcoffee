#include "clubhub/registration.hpp"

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
    if (status_ == RegistrationStatus::CheckedIn) {
        throw RegistrationError("Cannot cancel a checked-in registration.");
    }
    if (now >= eventStart) {
        throw RegistrationError("Cannot cancel after the event starts.");
    }
    status_ = RegistrationStatus::Cancelled;
}

void Registration::checkIn() {
    if (status_ == RegistrationStatus::Cancelled) {
        throw RegistrationError("Cannot check in a cancelled registration.");
    }
    status_ = RegistrationStatus::CheckedIn;
}

} // namespace clubhub