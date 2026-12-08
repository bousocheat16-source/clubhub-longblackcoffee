# V-Model Trace · REQ-12 (ITC Club Hub)

**Requirement:** `REQ-12` — A student can cancel a registration until 24 hours before the start of the event (cancellation closes once less than 24 hours remain before start).

## Four-Level Traceability Matrix

| Level | Left Side (Defines) | Right Side (Verifies) |
|---|---|---|
| **Requirement ↔ Acceptance Test** | `REQ-12`: Student cancels an active registration at least 24h before event start; rejected inside the 24h window. | `AT-12`: Gherkin scenarios run with the client at Sprint Review using event `2026-11-07T14:00` and student `S001`:<br>• **Allowed (`2026-11-06T14:00:00`)**: status becomes `Cancelled`, seat count increments by 1.<br>• **Boundary allowed (`2026-11-06T14:00:00`)**: status becomes `Cancelled`, seat count increments by 1.<br>• **Boundary rejected (`2026-11-06T14:00:01`, 1s late)**: rejected with deadline message, status stays `Confirmed` / `Registered`, seat count unchanged. |
| **System Specification ↔ System Test** | `SYS-12`: CLI cancellation command (`cancel`) and registration state rule validate event start timestamp against current system time before persisting state change. | `ST-12`: End-to-end CLI test running `cancel` against a test event/registration dataset with mocked clock at `start - 24h` (succeeds, exit code 0) and `start - 24h + 1s` (fails with clear error message, registration unchanged). |
| **Architecture Design ↔ Integration Test** | `ARCH-12`: `RegistrationService::cancel(...)` coordinates domain cancellation check with `RegistrationRepository` and `EventRepository` persistence boundaries. | `IT-12`: Integration test wiring `RegistrationService` with repository implementation/test double: verifies `start - 24h` updates and persists registration status plus available seats, while `start - 24h + 1s` leaves persisted state untouched. |
| **Module Design ↔ Unit Test** | `MOD-12`: `clubhub::canCancel(now, start)` in `include/clubhub/CancellationPolicy.hpp` (`constexpr bool` using `std::chrono::sys_seconds`). | `UT-12` (`tests/cancellation_rule_test.cpp`):<br>• `UT-12a` (`start - 24h`): returns `true` (exact boundary allowed)<br>• `UT-12b` (`start - 24h + 1s`): returns `false` (1 second inside window rejected)<br>• `UT-12c` (`start - 7 days`): returns `true` (well before window)<br>• `UT-12d` (`start + 1h`): returns `false` (event already started) |

## Feature: Cancel a registration (REQ-12, acceptance test AT-12)

  Background:
    Given the event "Robotics Workshop" starts on 2026-11-07 at 14:00
    And student "S001" is registered for "Robotics Workshop"

  Scenario: Cancellation at or before 24 hours before the start is allowed
    Given the current time is 2026-11-06 14:00:00
    When student "S001" cancels the registration
    Then the cancellation is accepted
    And the registration status is "Cancelled"
    And one seat becomes free

  Scenario: Cancellation less than 24 hours before the start is rejected
    Given the current time is 2026-11-06 14:00:01
    When student "S001" attempts to cancel the registration
    Then the cancellation is rejected with a message that cancellation closed 24 hours before the event
    And the registration status remains active
    And no seat is freed
