// src/registration_rules.cpp
#include "clubhub/registration_rules.hpp"
#include <string>

namespace clubhub {

namespace {
std::string_view triggerName(Trigger t) {
    switch (t) {
        case Trigger::SeatFreed: return "seatFreed";
        case Trigger::Cancel:    return "cancel";
        case Trigger::CheckIn:   return "checkIn";
    }
    return "unknown";
}
} // namespace

std::string_view toString(RegistrationStatus s) {
    switch (s) {
        case RegistrationStatus::Registered: return "Registered";
        case RegistrationStatus::Cancelled:  return "Cancelled";
        case RegistrationStatus::CheckedIn:  return "CheckedIn";
        case RegistrationStatus::Waitlisted: return "Waitlisted";
    }
    return "Unknown";
}

RegistrationStatus next(RegistrationStatus from, Trigger t) {
    switch (from) {
        case RegistrationStatus::Registered:
            if (t == Trigger::Cancel)  return RegistrationStatus::Cancelled;
            if (t == Trigger::CheckIn) return RegistrationStatus::CheckedIn;
            break;
        case RegistrationStatus::Waitlisted:
            if (t == Trigger::SeatFreed) return RegistrationStatus::Registered;
            if (t == Trigger::Cancel)    return RegistrationStatus::Cancelled;
            break;
        case RegistrationStatus::Cancelled:
        case RegistrationStatus::CheckedIn:
            break;
    }
    throw IllegalTransition(
        "Illegal transition: " + std::string(toString(from)) +
        " on " + std::string(triggerName(t)));
}

} // namespace clubhub
