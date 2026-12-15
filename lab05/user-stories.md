# User Stories · ITC Club Hub
Version 0.1 · 2026-12-14 · Team longblackcoffee

## User Stories

### US-01 · Register a club
**As a** club leader

**I want** to register my club with a name and description

**so that** it can be reviewed and approved to publish events.

Priority: TBD · Source: FR-01 · Size: TBD

```gherkin
Scenario: New club registration is pending
  Given no club named "Robotics Club" exists
  When I register "Robotics Club" with description "Building autonomous robots" and my student ID
  Then the Club status is set to Pending
  And the administrator sees "Robotics Club" in the pending approval list

Scenario: Duplicate club name rejected
  Given a club named "Robotics Club" already exists
  When I register "Robotics Club" with description "Another club" and my student ID
  Then the registration is rejected with "Club name already exists"
```

### US-02 · Approve or reject a club
**As an** administrator

**I want** to approve or reject pending club registrations

**so that** only legitimate student clubs can publish events on the platform.

Priority: TBD · Source: FR-02 · Size: TBD

```gherkin
Scenario: Approve a pending club
  Given a Club "Robotics Club" has status Pending
  When I approve "Robotics Club"
  Then the Club status becomes Approved
  And the club leader can now publish events

Scenario: Reject a pending club
  Given a Club "Gaming Society" has status Pending
  When I reject "Gaming Society" with reason "Missing faculty advisor"
  Then the Club status becomes Rejected
  And the club cannot publish events
```

### US-03 · Publish an event
**As a** club leader

**I want** to publish an event with title, date, time, location, capacity, and description

**so that** students can discover and register for my club's activity.

Priority: TBD · Source: FR-03, FR-04 · Size: TBD

```gherkin
Scenario: Approved club publishes a valid future event
  Given my Club "Robotics Club" has status Approved
  When I publish an event "Arduino 101" for a future date with capacity 30 in "Room F-201"
  Then the Event is saved and visible to students
  And available seats equal 30

Scenario: Unapproved club cannot publish an event
  Given my Club "New Debate Club" has status Pending
  When I attempt to publish an event "Intro Debate"
  Then the action is rejected with "Only approved clubs can publish events"
```

### US-04 · Edit an upcoming event
**As a** club leader

**I want** to update the location or description of my upcoming event

**so that** registered students have accurate event details.

Priority: TBD · Source: FR-05 · Size: TBD

```gherkin
Scenario: Update event location before start time
  Given I own an upcoming Event "Arduino 101" in "Room F-201"
  When I update the location to "Auditorium A"
  Then the Event location is updated to "Auditorium A"

Scenario: Cannot reduce capacity below current registrations
  Given Event "Arduino 101" has 25 Registered students
  When I try to update capacity to 20
  Then the update is rejected with "Capacity cannot be less than current registrations"
```

### US-05 · Browse upcoming events
**As a** student

**I want** to browse all upcoming events across all clubs

**so that** I can find activities that match my interests and schedule.

Priority: TBD · Source: FR-06 · Size: TBD

```gherkin
Scenario: View list of upcoming events
  Given there are 3 upcoming events and 2 past events in the system
  When I browse upcoming events
  Then I see the 3 upcoming events with title, club name, date, time, location, and remaining seats
  And past events are excluded from the default list

Scenario: Filter events by club
  Given events exist for "Robotics Club" and "Music Club"
  When I filter events by "Robotics Club"
  Then only events hosted by "Robotics Club" are displayed
```

### US-06 · View event details
**As a** student

**I want** to view the full description, capacity, and cancellation deadline of an event

**so that** I can decide whether to register.

Priority: TBD · Source: FR-06 · Size: TBD

```gherkin
Scenario: View details of an open event
  Given Event "Arduino 101" has capacity 30 and 27 Registered students
  When I view details for "Arduino 101"
  Then I see the full description, location, and "3 seats remaining"

Scenario: View details of a full event
  Given Event "Hackathon Kickoff" has capacity 50 and 50 Registered students
  When I view details for "Hackathon Kickoff"
  Then I see "0 seats remaining (Full)"
```

### US-07 · Register for an event
**As a** student

**I want** to register for an upcoming event with available capacity

**so that** my seat is reserved.

Priority: TBD · Source: FR-07, FR-08, FR-09 · Size: TBD

```gherkin
Scenario: Successful registration for an open future event
  Given Event "Arduino 101" is in the future and has 3 seats remaining
  And I am not already registered for "Arduino 101"
  When I register for "Arduino 101" with my Student ID, name, and email
  Then a Registration is created with status Registered
  And remaining seats for "Arduino 101" decrease to 2

Scenario: Prevent duplicate registration
  Given I already have a Registration with status Registered for "Arduino 101"
  When I attempt to register for "Arduino 101" again
  Then the registration is rejected with "Student is already registered for this event"

Scenario: Reject registration for a past event
  Given Event "Orientation 2025" has a start date in the past
  When I attempt to register for "Orientation 2025"
  Then the registration is rejected with "Cannot register for past events"
```

### US-11 · Receive an event reminder
**As a** student

**I want** to receive a reminder before a registered event begins

**so that** I do not forget to attend.

Priority: TBD · Source: FR-13 · Size: TBD

```gherkin
Scenario: Reminder generated for registered student 24 hours prior
  Given I have a Registration with status Registered for "Arduino 101"
  And the current time reaches 24 hours before "Arduino 101" starts
  When the reminder process runs
  Then a reminder notification is generated for my email with event title, time, and location

Scenario: No reminder sent for cancelled registration
  Given my Registration for "Arduino 101" has status Cancelled
  When the reminder process runs
  Then no reminder notification is generated for me
```

### US-12 · Check in registered students at the door
**As an** organiser

**I want** to check in students at the event entrance using their Student ID

**so that** we record accurate attendance and verify registration.

Priority: TBD · Source: FR-14 · Size: TBD

```gherkin
Scenario: Check in a registered student
  Given Student "e20230001" has a Registration with status Registered for "Arduino 101"
  When I check in "e20230001" for "Arduino 101"
  Then the Registration status changes to CheckedIn
  And the system displays "Check-in confirmed"

Scenario: Reject check-in for unregistered student
  Given Student "e20239999" has no Registration for "Arduino 101"
  When I attempt to check in "e20239999" for "Arduino 101"
  Then the check-in is rejected with "Student is not registered for this event"

Scenario: Prevent duplicate check-in
  Given Student "e20230001" already has status CheckedIn for "Arduino 101"
  When I attempt to check in "e20230001" again
  Then the check-in is rejected with "Student is already checked in"
```

### US-13 · View real-time event attendance
**As an** organiser

**I want** to view the list of registered and checked-in students for my event

**so that** I know how many people have arrived versus total registrations.

Priority: TBD · Source: FR-15 · Size: TBD

```gherkin
Scenario: View attendance summary for an event
  Given Event "Arduino 101" has 25 Registered students and 18 CheckedIn students
  When I view attendance for "Arduino 101"
  Then I see "Checked in: 18 / 25" and the list of student names and IDs with statuses

Scenario: Organiser cannot view attendance for another club's event
  Given I am an organiser for "Robotics Club"
  When I attempt to view attendance for "Music Club" event "Jazz Night"
  Then access is denied with "Permission denied: not an organiser for this event"
```

### US-14 · Export event attendance list
**As an** organiser

**I want** to export the final attendance list of my event to CSV

**so that** I can submit proof of participation for club records.

Priority: TBD · Source: FR-15 · Size: TBD

```gherkin
Scenario: Export attendance CSV after event
  Given Event "Arduino 101" has completed with 20 CheckedIn and 5 Registered (no-show) students
  When I export attendance for "Arduino 101"
  Then a CSV file is generated containing Student ID, Name, Email, and RegistrationStatus

Scenario: Export for event with zero registrations
  Given Event "Workshop X" has 0 registrations
  When I export attendance for "Workshop X"
  Then a CSV file with only headers is generated and a warning "No attendance records found" is shown
```

### US-15 · Generate monthly club activity report
**As an** administrator

**I want** to generate a monthly activity report across all approved clubs

**so that** the Student Affairs Office can evaluate club engagement and budget requests.

Priority: TBD · Source: FR-16 · Size: TBD

```gherkin
Scenario: Generate monthly report with event and attendance totals
  Given "Robotics Club" hosted 2 events in October with 45 total CheckedIn students
  And "Music Club" hosted 1 event in October with 30 total CheckedIn students
  When I generate the activity report for October
  Then the report lists each club, number of events held, total registrations, and total checked-in attendees

Scenario: Generate report for a month with no events
  Given no events were held in August
  When I generate the activity report for August
  Then the report displays "0 events held" across all clubs
```

### US-16 · Audit club status and compliance
**As an** administrator

**I want** to view all clubs grouped by their approval status (Pending, Approved, Rejected)

**so that** I can follow up on overdue reviews or inactive clubs.

Priority: TBD · Source: FR-02, FR-16 · Size: TBD

```gherkin
Scenario: Filter clubs by status
  Given there are 2 Pending clubs, 10 Approved clubs, and 1 Rejected club
  When I view the club directory filtered by Pending
  Then only the 2 Pending clubs are displayed

Scenario: Suspend an approved club
  Given "Robotics Club" has status Approved
  When I change its status to Rejected due to policy violation
  Then "Robotics Club" can no longer publish new events
```

### INVEST Check

| Criterion | US-01 · Register a club | US-07 · Register for an event | US-12 · Check in registered students at the door |
| ----------|-------------------------|-------------------------------|--------------------------------------------------|
| Independent | Can be implemented and tested first without depending on events or registrations. | Depends on an existing event (US-03), but can be tested independently with seed event data. | Depends on existing registrations (US-07), but can be tested using pre-populated registration records. |
| Negotiable | The exact optional fields (e.g., club logo or social links) are flexible as long as name, description, and leader ID are captured. | The UI/CLI prompt layout is negotiable, while business rules (capacity, past date, no duplicates) are fixed. | Input method (manual Student ID entry vs. barcode scanner input) is negotiable for the CLI version. |
| Valuable | Establishes the root entity (Club) required for clubs to onboard onto ITC Club Hub. | Delivers the primary student value: replacing paper sign-ups with instant digital seat reservation. | Eliminates long entrance queues and replaces manual paper checklists with instant verification. |
| Estimable | Clear inputs, uniqueness check, and Pending state transition make it straightforward to estimate. | Domain model (Registration, RegistrationService
