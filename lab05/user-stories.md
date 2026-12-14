# User Stories · ITC Club Hub
Version 0.1 · 2026-12-14 · Team <longblackcoffee>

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

