// include/clubhub/registration_rules.hpp
#pragma once
#include <stdexcept>
#include <string_view>
#include "clubhub/registration.hpp"

namespace clubhub {

enum class Trigger { SeatFreed, Cancel, CheckIn };

class IllegalTransition : public std::logic_error {
public:
    using std::logic_error::logic_error;
};

std::string_view toString(RegistrationStatus s);

// Returns the state after trigger t, or throws IllegalTransition
// for every arrow that is not in the diagram "Registration life cycle".
RegistrationStatus next(RegistrationStatus from, Trigger t);

} // namespace clubhub
