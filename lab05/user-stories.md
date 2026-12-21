# User Stories · ITC Club Hub
Version 1.1 · 2026-12-15 · Team longblackcoffee

## User Stories

### US-01 · Browse upcoming events
**As a** student
**I want** to browse all published upcoming events from approved clubs in chronological order with remaining seats and cancellation deadlines
**so that** I can discover campus activities and check rules before registering.
Priority: Must · Source: FR-04 · Size: 2

```gherkin
Scenario: Approved club events appear in chronological order with deadlines
  Given club "Robotics Club" has status Approved with event "Intro to ROS" on "2026-11-10 14:00"
  And club "AI Society" has status Approved with event "LLM Workshop" on "2026-11-08 09:00"
  And club "Unverified Club" has status Pending with event "Secret Meetup" on "2026-11-07 10:00"
  When a student lists upcoming events
  Then "LLM Workshop" is listed before "Intro to ROS"
  And "Secret Meetup" is not shown
  And each event shows title, date and time, location, remaining seats, cancellation deadline (start - 24 h), and description

Scenario: Full event shows explicit full and waiting-list indicator
  Given approved event "Hackathon kickoff" has capacity 50 and 50 Registered students
  When a student lists upcoming events
  Then "Hackathon kickoff" displays "FULL · join waiting list" and 0 remaining seats
```

### US-02 · Register for an event
**As a** student
**I want** to register for an upcoming event with available seats and receive a confirmation email
**so that** my place is reserved without overbooking or duplicate entries.
Priority: Must · Source: FR-05, FR-06, FR-07, FR-14 · Size: 5

```gherkin
Scenario: Successful registration reserves a seat and sends confirmation
  Given event "E001" starts in the future with capacity 30 and 29 active registrations
  And student "e20250046" is not registered for "E001"
  When student "e20250046" registers for "E001"
  Then the Registration status is Registered
  And remaining seats for "E001" becomes 0
  And a confirmation e-mail is sent to the student's e-mail address

Scenario: Registration rejected when event is full
  Given event "E001" has capacity 30 and 30 active registrations
  When student "e20250099" attempts to register for "E001"
  Then the registration is rejected with "Event is full"
  And active registrations remain 30

Scenario: Registration rejected for duplicate booking or past event
  Given student "e20250046" already has status Registered for "E001"
  When student "e20250046" attempts to register again for "E001"
  Then the registration is rejected with "Already registered"
  And registering for an event whose start time is in the past is rejected with "Event has already started"
```

### US-03 · Cancel an event registration
**As a** student
**I want** to cancel my active registration up to 24 hours before the event starts
**so that** my seat is freed for another student while organisers keep a reliable headcount.
Priority: Must · Source: FR-08a, FR-08b · Size: 3

```gherkin
Scenario: Cancellation at exactly 24 hours before start succeeds
  Given event "E001" starts on "2026-11-07 14:00:00" with 10 remaining seats
  And student "e20250046" has status Registered for "E001"
  When student "e20250046" cancels at "2026-11-06 14:00:00"
  Then the Registration status becomes Cancelled
  And remaining seats for "E001" becomes 11

Scenario: Cancellation 1 second past the 24-hour boundary is rejected
  Given event "E001" starts on "2026-11-07 14:00:00" with 10 remaining seats
  And student "e20250046" has status Registered for "E001"
  When student "e20250046" attempts to cancel at "2026-11-06 14:00:01"
  Then the cancellation is rejected with "Cancellation closed 24 hours before start"
  And the Registration status remains Registered
  And remaining seats remain 10
```

### US-04 · Publish a club event
**As a** club leader
**I want** to publish a new event with title, date/time, location, positive capacity, and description once my club is approved
**so that** students can immediately see and register for our activity.
Priority: Must · Source: FR-03 · Size: 3

```gherkin
Scenario: Approved club publishes a valid event
  Given club "Robotics Club" has status Approved
  When the club leader publishes "Git Workshop" on "2026-11-12 15:00" at "Room J603" with capacity 40
  Then the Event is saved and appears in the public upcoming events list

Scenario: Pending or rejected club cannot publish an event
  Given club "New Club" has status Pending
  When the club leader attempts to publish an event with capacity 30
  Then the request is rejected with "Only Approved clubs can publish events"
  And no Event is created
```

### US-05 · Submit a new club registration
**As a** club leader
**I want** to submit a new club registration with a unique name, category, description, and my student ID
**so that** the administration can review and approve my club.
Priority: Must · Source: FR-01 · Size: 2

```gherkin
Scenario: New club is created in Pending status
  Given no club named "CyberSec ITC" exists
  When I register "CyberSec ITC" with category "Technology", a description, and student ID "e20250046"
  Then the Club is saved with ClubStatus Pending
  And the administrator sees "CyberSec ITC" in the pending approval list

Scenario: Duplicate club name is rejected
  Given a club named "CyberSec ITC" already exists
  When I attempt to register "CyberSec ITC"
  Then the registration is rejected with "Club name already used"
```

### US-06 · Approve or reject a pending club
**As an** administrator
**I want** to approve or reject pending club registrations and persist the updated status
**so that** only verified student clubs can publish campus events.
Priority: Must · Source: FR-02a, FR-02b · Size: 2

```gherkin
Scenario: Administrator approves a pending club
  Given club "CyberSec ITC" has ClubStatus Pending
  When the administrator approves "CyberSec ITC"
  Then the ClubStatus becomes Approved and is persisted in clubs.csv

Scenario: Administrator rejects a pending club
  Given club "Fake Club" has ClubStatus Pending
  When the administrator rejects "Fake Club"
  Then the ClubStatus becomes Rejected and is persisted in clubs.csv
```

### US-07 · Check in registered students at the door
**As an** organiser
**I want** to check in registered students at the entrance and view live registered, checked-in, and remaining seat counts
**so that** door entry is fast, duplicate scans are caught, and attendance is accurate.
Priority: Must · Source: FR-09a, FR-09b, FR-10 · Size: 5

```gherkin
Scenario: Valid registered student checks in and updates live counts
  Given event "E001" has capacity 40, 20 Registered students, and 5 CheckedIn students
  And student "e20250046" has status Registered for "E001"
  When the organiser checks in "e20250046" for "E001"
  Then the Registration status becomes CheckedIn
  And live counts display 20 registered, 6 checked-in, and 20 remaining seats

Scenario: Duplicate check-in is rejected
  Given student "e20250046" already has status CheckedIn for "E001"
  When the organiser scans "e20250046" a second time for "E001"
  Then the check-in is rejected with "Already checked in"
  And the checked-in count does not change
```

### US-08 · Persist data safely in CSV files
**As an** administrator
**I want** clubs, events, students, memberships, and registrations saved in CSV files with formula-injection protection
**so that** records survive restarts and exported spreadsheets cannot execute malicious formulas.
Priority: Must · Source: FR-13a, FR-13b · Size: 3

```gherkin
Scenario: Saved entities reload cleanly from CSV files
  Given club "Robotics Club" and event "E001" are saved to CSV files
  When the CLI restarts and loads data/clubs.csv and data/events.csv
  Then "Robotics Club" and "E001" are restored with identical fields

Scenario: Formula-triggering characters are neutralised on CSV export
  Given a club description starts with "=CMD|' /C calc'!A0"
  When records are exported to CSV
  Then the exported cell is prefixed with "'" so spreadsheets treat it as plain text
```

### US-09 · Generate monthly club activity report
**As an** administrator
**I want** to generate a monthly report showing total events, registrations, and checked-in students per club
**so that** Student Affairs can review campus engagement without exposing individual student data.
Priority: Must · Source: FR-12, NFR-12 · Size: 5

```gherkin
Scenario: Monthly report shows aggregated totals per club
  Given "Robotics Club" held 2 events in "2026-11" with 60 registrations and 52 CheckedIn records
  When the administrator generates the monthly report for "2026-11"
  Then the report shows "Robotics Club: 2 events, 60 registrations, 52 checked-in"
  And no individual student names or phone numbers appear

Scenario: Club with no events in the selected month shows zero totals
  Given "Music Club" held 0 events in "2026-11"
  When the administrator generates the monthly report for "2026-11"
  Then the report shows "Music Club: 0 events, 0 registrations, 0 checked-in"
```

### US-10 · Join waiting list for a full event
**As a** student
**I want** to join a waiting list when an event has reached maximum capacity
**so that** I can take a seat if a registered student cancels.
Priority: Should · Source: FR-06, NFR-05 · Size: 8

```gherkin
Scenario: Student joins waiting list on a full event
  Given event "E002" has capacity 30 and 30 Registered students
  When student "e20250099" requests to join the waiting list for "E002"
  Then a Registration is created with status Waitlisted

Scenario: Duplicate waiting-list entry is rejected
  Given student "e20250099" already has status Waitlisted for "E002"
  When student "e20250099" requests to join the waiting list again
  Then the request is rejected with "Already on waiting list"
```

### US-11 · Receive 24-hour opt-in event reminder
**As a** student
**I want** to receive an email reminder 24 hours before an event (and SMS only if I opted in)
**so that** I do not miss upcoming sessions while keeping my phone number optional.
Priority: Should · Source: FR-11a, FR-11b, NFR-10 · Size: 3

```gherkin
Scenario: Registered student without SMS opt-in receives email only
  Given student "e20250046" is Registered for "E001" starting in 24 hours and has not opted into SMS
  When the 24-hour reminder job runs
  Then an email reminder is sent to "e20250046"
  And 0 SMS messages are sent

Scenario: Registered student with SMS opt-in receives email and SMS
  Given student "e20250047" is Registered for "E001" starting in 24 hours and opted into SMS with phone "012 345 678"
  When the 24-hour reminder job runs
  Then both an email reminder and an SMS reminder are sent to "e20250047"
```

### US-12 · Queue door check-ins offline when Wi-Fi drops
**As an** organiser
**I want** to queue check-ins locally when hall Wi-Fi drops and upload them oldest-first when reconnected
**so that** the entrance queue keeps moving with zero lost attendance records.
Priority: Should · Source: FR-09a, FR-09b, NFR-02b · Size: 5

```gherkin
Scenario: Offline check-ins are queued and synced oldest-first
  Given the organiser device is offline during door check-in for "E001"
  When the organiser scans "e20250046" at 18:01 and "e20250047" at 18:02
  Then both scans are stored locally in Pending state
  And when Wi-Fi returns, "e20250046" is uploaded before "e20250047" with 0 check-ins lost

Scenario: Duplicate offline scan on the same device is ignored
  Given "e20250046" is already queued offline for "E001"
  When the organiser scans "e20250046" again while offline
  Then the duplicate enqueue returns false and displays "Already queued"
```

### US-13 · Filter upcoming events by club or category
**As a** student
**I want** to filter upcoming events by club name or category
**so that** I can quickly find workshops matching my interests.
Priority: Should · Source: FR-04 · Size: 2

```gherkin
Scenario: Filtering by club returns only that club's upcoming events
  Given "Robotics Club" and "AI Society" both have upcoming approved events
  When a student filters upcoming events by "Robotics Club"
  Then only events belonging to "Robotics Club" are displayed

Scenario: Filter with no matching events displays clear empty message
  Given no approved club has upcoming events in category "Sports"
  When a student filters upcoming events by category "Sports"
  Then the system displays "0 event(s)"
```

### US-14 · View aggregated attendance stats by faculty and year
**As a** club leader
**I want** to view aggregated attendance totals grouped by faculty and year for students who opted in
**so that** I can tailor future workshops without seeing individual student profiles.
Priority: Could · Source: FR-12, NFR-13 · Size: 3

```gherkin
Scenario: Aggregated department counts are displayed without personal identifiers
  Given 12 opted-in students from "GIC Year 2" checked in to "E001"
  When the club leader views faculty and year statistics for "E001"
  Then the output shows "GIC Year 2: 12" with 0 student names or IDs listed

Scenario: Students who declined facultyAndYear are excluded from breakdown
  Given student "e20250046" left facultyAndYear blank
  When the club leader views faculty and year statistics
  Then "e20250046" is counted only in total headcount and not under any faculty row
```

### US-15 · Export personal data and purge expired records
**As a** student
**I want** to view my stored profile, clear optional fields (`phone`, `facultyAndYear`), and have expired data purged automatically
**so that** my personal data follows Lab-03 privacy and retention rules.
Priority: Could · Source: FR-13a, FR-15, NFR-07–NFR-13 · Size: 3

```gherkin
Scenario: Withdrawing SMS consent deletes the stored phone number immediately
  Given student "e20250046" opted into SMS with phone "012 345 678"
  When student "e20250046" withdraws SMS consent
  Then the phone column for "e20250046" is cleared immediately

Scenario: Running clubhub purge enforces retention rules
  Given a test record has 6 months of inactivity and past-semester check-in rows
  When the administrator runs "clubhub purge"
  Then the inactive phone number is deleted and semester check-ins are replaced by per-event totals
```

---

## INVEST Check

| Criterion | US-02 · Register for an event | US-03 · Cancel an event registration | US-07 · Check in registered students at the door |
|---|---|---|---|
| **Independent** | Needs an approved event (`US-04`), but can be built and tested with seed CSV event data. | Can be tested independently with a fixture `Registration` and injected system clock. | Can be tested independently with pre-populated `Registered` CSV rows. |
| **Negotiable** | CLI arguments and confirmation wording can change; capacity, duplicate, and past-event rules cannot. | Error message phrasing is open; the 24-hour boundary (`C2`) is fixed. | Typed ID vs. QR scan input is open; duplicate rejection and `CheckedIn` state are fixed. |
| **Valuable** | Eliminates manual chat sign-ups, double bookings, and room overbooking (`N-03`). | Balances student flexibility with organiser headcount accuracy (`C2`). | Removes the door bottleneck (`200` arrivals in `10 min`) and provides live counts (`N-06`). |
| **Estimable** | Team sized it at 5 SP covering 3 guard rules plus email confirmation. | Team sized it at 3 SP because `CancellationPolicy.hpp` is already prototyped. | Team sized it at 5 SP for CLI check-in, duplicate guard, and live counts. |
| **Small** | Fits comfortably inside Sprint 1 alongside other core Must stories. | Fits in Sprint 1 (3 SP). | Fits in Sprint 2 (5 SP); offline queueing is split into `US-12`. |
| **Testable** | Verified by 3 Gherkin scenarios (happy path, full, duplicate/past). | Verified on both sides of the boundary (`24 h` vs. `24 h - 1 s`). | Verified by valid check-in, live counts, and `"Already checked in"` duplicate scan. |