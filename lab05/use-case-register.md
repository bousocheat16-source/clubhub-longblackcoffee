### 2. `lab05/use-case-register.md`

```markdown
# UC-02 · Register for an event
Version 0.1 · 2026-12-14 · Team <longblackcoffee>

- **Primary actor:** Student
- **Level:** User goal
- **Stakeholders and interests:**
  - **Student:** Wants to reserve a seat quickly, avoid duplicate bookings, and receive clear confirmation or error feedback.
  - **Club Leader / Organiser:** Wants an accurate headcount that strictly respects room capacity limits.
  - **Administrator:** Wants valid student identification (Student ID, name, email) recorded for campus event accountability.
- **Precondition:**
  - The target `Event` exists in the system and belongs to an `Approved` `Club`.
  - The student has browsed or selected the event ID.
- **Trigger:** The student initiates the command/action to register for a specific event (`RegistrationService::registerStudent`).

## Main success scenario

1. The student selects an event and requests to register by providing their Student ID, full name, email, and optional phone number.
2. The system verifies that the event's start date and time are in the future relative to the current system clock.
3. The system verifies that the student does not already have an active `Registration` (`Registered` or `Waitlisted`) for the same event.
4. The system checks the event's current count of `Registered` students against its maximum capacity and confirms at least one seat is available.
5. The system validates that mandatory personal fields (Student ID, name, email) are non-empty and properly formatted.
6. The system creates a new `Registration` record with status `Registered`, decrements the remaining available seat count by 1, and persists the updated state.
7. The system displays a registration confirmation message including the event title, date, location, and registration status (`Registered`).

## Alternative flows

- **2a. The event is in the past:**
  1. At step 2, the system detects that the event's start timestamp is earlier than or equal to the current timestamp.
  2. The system rejects the registration request and displays the error: `"Registration failed: cannot register for past events."`
  3. The use case terminates without creating a `Registration`.

- **3a. The student is already registered:**
  1. At step 3, the system finds an existing `Registration` for the same Student ID and Event ID with status `Registered` (or `Waitlisted`).
  2. The system rejects the registration request and displays the error: `"Registration failed: student is already registered for this event."`
  3. The use case terminates without altering the existing registration or seat count.

- **4a. The event is at full capacity:**
  1. At step 4, the system finds that the number of `Registered` students equals the event's maximum capacity (0 seats remaining).
  2. The system informs the student that the event is full and offers the option to join the waiting list (extends to **US-08**).
  3. If the student declines (or waiting list is unavailable), the system displays `"Registration failed: event is at full capacity"` and terminates without creating a `Registration`.

- **5a. Missing or invalid student details:**
  1. At step 5, one or more required fields (Student ID, name, or email) are missing or invalid.
  2. The system displays a validation error specifying the missing/invalid field and prompts the student to re-enter their details (returns to step 1).

## Postcondition

- **Success:** A new `Registration` entity with status `Registered` is saved in storage, and the event's remaining seat count is reduced by 1.
- **Failure / Alternative termination:** No `Registration` is created (unless the student explicitly joins the waiting list in flow 4a), and the event's available seat count remains unchanged.

## Flow Diagram

```mermaid
flowchart TD
    Start([Student selects Register with details]) --> CheckFuture{Event start time<br/>in the future?}
    CheckFuture -- No --> ErrPast[Reject: Event is in the past] --> EndFail([End: No registration])
    CheckFuture -- Yes --> CheckDup{Student already<br/>registered?}
    CheckDup -- Yes --> ErrDup[Reject: Duplicate registration] --> EndFail
    CheckDup -- No --> CheckCap{Available seats<br/>> 0?}
    CheckCap -- No --> OfferWaitlist[Inform event full /<br/>Offer waiting list] --> EndFail
    CheckCap -- Yes --> CheckFields{Valid ID, name,<br/>and email?}
    CheckFields -- No --> ErrFields[Show field validation error] --> Start
    CheckFields -- Yes --> SaveReg[Create Registration: Registered<br/>Decrement remaining seats]
    SaveReg --> Confirm[Display registration confirmation] --> EndSuccess([End: Registered])
