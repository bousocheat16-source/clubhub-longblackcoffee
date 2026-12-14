# ITC Club Hub · Software Requirements Specification
Structure adapted from ISO/IEC/IEEE 29148:2018

| Version | Date | Author | Change |
|---------|------|--------|--------|
| 0.1 | 2026-10-12 | <name> | First draft from requirements.md |

## 1 Introduction
### 1.1 Purpose
### 1.2 Scope              (in scope / out of scope)
### 1.3 Product overview   (users, main functions, limitations)
### 1.4 Definitions        (at least 8 terms)
## 2 References            (lab01 to lab04 files, ISO/IEC/IEEE 29148:2018)
## 3 Specific requirements
### 3.1 External interfaces   (CLI commands, CSV or JSON files)
### 3.2 Functions
- FR-01 The system shall register a club with a unique name, category, description and leader student ID, and set its status to `Pending`.
  Priority: Must · Source: N-01, UR-01 · Verification: test
- FR-02a The system shall let an administrator set a `Pending` club to `Approved` or `Rejected`.
  Priority: Must · Source: N-01, N-05, UR-02 · Verification: test
- FR-02b The system shall record the new club status after every approval or rejection.
  Priority: Must · Source: N-01, N-05, UR-02 · Verification: test
- FR-03 The system shall accept an event (title, start date and time, location, capacity greater than 0, description) only from a club with status `Approved`.
  Priority: Must · Source: N-01, N-10, N-13, UR-03 · Verification: test
- FR-04 The system shall list all published events of approved clubs in chronological order, each with title, date and time, location, remaining seats and description.
  Priority: Must · Source: N-02, N-14, UR-04 · Verification: test
- FR-05 The system shall reject a registration for an event whose start time is not later than the current time.
  Priority: Must · Source: N-03, N-11, UR-05 · Verification: test
- FR-06 The system shall reject a registration when the number of active registrations equals the event capacity.
  Priority: Must · Source: N-03, N-11, UR-05 · Verification: test
- FR-07 The system shall reject a registration when the student already has an active registration for the same event.
  Priority: Must · Source: N-03, N-11, UR-05 · Verification: test
- FR-08a The system shall accept a cancellation only when start time minus current time is at least 24 hours (exactly 24 h is accepted, 24 h minus 1 s is rejected).
  Priority: Must · Source: N-04, N-11, N-12, UR-06 · Verification: test
- FR-08b The system shall free one seat as soon as a cancellation is accepted.
  Priority: Must · Source: N-04, N-11, N-12, UR-06 · Verification: test
- FR-09a The system shall set a `Registered` student's registration to `CheckedIn` when an organiser checks that student in.
  Priority: Must · Source: N-06, UR-07 · Verification: test
- FR-09b The system shall reject a second check-in of the same student with the message "Already checked in".
  Priority: Must · Source: N-06, UR-07 · Verification: test
- FR-10 The system shall show the organiser the number of registered, checked-in and remaining seats for an event.
  Priority: Must · Source: N-06, UR-07 · Verification: test
- FR-11a The system shall send a reminder e-mail 24 hours before the start to every student with a `Registered` registration.
  Priority: Must · Source: N-14, UR-08 · Verification: test
- FR-11b The system shall send the reminder by SMS only to students who opted in with a phone number.
  Priority: Must · Source: N-14, UR-08 · Verification: test
- FR-12 The system shall produce a monthly report with, for each club, the number of events, registrations and checked-in students.
  Priority: Must · Source: N-05, N-13, UR-09 · Verification: test
- FR-13a The system shall store clubs, events, students, memberships and registrations in CSV files.
  Priority: Must · Source: N-01, UR-03, UR-09 · Verification: inspection
- FR-13b The system shall prefix any exported cell starting with `=`, `+`, `-` or `@` so a spreadsheet does not run it as a formula.
  Priority: Must · Source: N-13, UR-09 · Verification: test
### 3.3 Usability (interaction capability)
### 3.4 Performance
### 3.5 Reliability
### 3.6 Security and privacy   (from the lab03 data inventory)
### 3.7 Design constraints
## 4 Verification             (method per requirement id)
## 5 Appendices
### 5.1 Assumptions and dependencies
### 5.2 Glossary
