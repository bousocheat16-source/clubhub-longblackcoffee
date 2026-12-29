// tests/registration_rules_test.cpp
#include <gtest/gtest.h>
#include <chrono>
#include "clubhub/registration_rules.hpp"

using clubhub::next;
using clubhub::RegistrationStatus;
using clubhub::Trigger;

// Four legal transitions
TEST(RegistrationRules, WaitlistedBecomesRegisteredWhenSeatFreed) {
    EXPECT_EQ(next(RegistrationStatus::Waitlisted, Trigger::SeatFreed),
              RegistrationStatus::Registered);
}

TEST(RegistrationRules, WaitlistedCanBeCancelled) {
    EXPECT_EQ(next(RegistrationStatus::Waitlisted, Trigger::Cancel),
              RegistrationStatus::Cancelled);
}

TEST(RegistrationRules, RegisteredCanBeCancelled) {
    EXPECT_EQ(next(RegistrationStatus::Registered, Trigger::Cancel),
              RegistrationStatus::Cancelled);
}

TEST(RegistrationRules, RegisteredCanCheckIn) {
    EXPECT_EQ(next(RegistrationStatus::Registered, Trigger::CheckIn),
              RegistrationStatus::CheckedIn);
}

// Three illegal transitions
TEST(RegistrationRules, CheckedInCannotBeCancelled) {
    EXPECT_THROW(next(RegistrationStatus::CheckedIn, Trigger::Cancel),
                 clubhub::IllegalTransition);
}

TEST(RegistrationRules, CancelledCannotCheckIn) {
    EXPECT_THROW(next(RegistrationStatus::Cancelled, Trigger::CheckIn),
                 clubhub::IllegalTransition);
}

TEST(RegistrationRules, WaitlistedCannotCheckIn) {
    EXPECT_THROW(next(RegistrationStatus::Waitlisted, Trigger::CheckIn),
                 clubhub::IllegalTransition);
}

// 24-hour guard (BR-03)
TEST(Registration, CancelLessThan24hBeforeStartThrows) {
    using namespace std::chrono_literals;
    const std::chrono::sys_seconds now{100h};
    const std::chrono::sys_seconds start = now + 23h + 59min;
    clubhub::Registration reg(1, 10, "e20240001", now - 2h);
    EXPECT_THROW(reg.cancel(now, start), clubhub::RegistrationError);
    EXPECT_EQ(reg.status(), RegistrationStatus::Registered);
}
