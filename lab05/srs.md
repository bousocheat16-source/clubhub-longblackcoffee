# ITC Club Hub · Software Requirements Specification
Structure adapted from ISO/IEC/IEEE 29148:2018

| Version | Date | Author | Change |
|---------|------|--------|--------|
| 0.1 | 2026-12-14 | Leng Choulita | First draft from requirements.md |
| 0.2 | 2026-12-14 | Leng Choulita | Section 1.1 - 3.2 |
| 0.3 | 2026-12-14 | Sron Lyfang   | Section 3.5 |
| 0.4 | 2026-12-14 | Sarim Sereyboth   | Section 3.7 |
| 0.5 | 2026-12-14 | Be Sovanntheavathana   | Section 3.4 |
| 0.6 | 2026-12-14 | Leng Choulita | Section 3.6, 4 - 5.2 |
| 0.7 | 2026-12-14 | Bou Socheat | Section 3.3 |
| 1.0 | 2026-12-14 | Team longblackcoffee | Baseline SRS v1.0 |
| 1.1 | 2026-12-15 | Be Sovanntheavathana | Applied CR-001 and CR-002 from prototype validation: FR-04 includes 24-hour cancellation deadline and FULL status label |
| 1.2 | 2026-12-15 | Leng Choulita | 	Baseline after peer review: fixed REV-01 to REV-07 and REV-09, kept REV-08 with reason (see lab05/srs-review.md) |
| 1.3 | 2026-12-16 | Bou Socheat, Leng Choulita, Be Sovanntheavathana | Incorporated Client Review (Q01-Q12) ded FR-16a/FR-16b (reschedule/cancel event and notify participants), updated NFR-02a and NFR-03, fixed Section 4 NFR-03 row |

## 1 Introduction
### 1.1 Purpose
This document specifies what ITC Club Hub shall do and the qualities it shall have in release 1. It is written for the team (to build and test), the Product Owner (to accept the work), the instructor acting as client (to confirm it), and the partner team that reviews it.

### 1.2 Scope              (in scope / out of scope)
ITC Club Hub lets student clubs of the Institute of Technology of Cambodia register, publish events, and manage registration, check-in and attendance. Release 1 is the C++20 core with a command-line front end and CSV file storage.

In scope:
- Club registration and administrator approval
- Event publishing, rescheduling, and cancellation by approved clubs
- Browsing events, registering and cancelling (24-hour rule)
- Reminders, event-change notifications, door check-in, attendance counts
- Monthly activity report
- Privacy and retention rules for student data

Out of scope for release 1:
- Online payments and membership fees
- Room booking and campus facility scheduling
- In-app chat between members
- Waiting list for full events (Should, deferred to Sprint 2 if capacity allows)
- Post-event feedback surveys and career-based participant sorting (deferred from Q1)
- Sharing student phone numbers with sponsors or any third party
- Graphical web or mobile user interface (the course models it, but release 1 builds the CLI core)
- Storing passwords (identity comes from the ITC student directory)

### 1.3 Product overview   (users, main functions, limitations)
Users:
- **Student** (about 3,000): browses events, registers, cancels, receives reminders and schedule-change notices.
- **Club leader**: registers the club, publishes events, and reschedules or cancels events when needed.
- **Organiser** (leader or helper): checks students in at the door (using phones/tablets with an offline backup list) and sees attendance.
- **Administrator** (Student Affairs Office, 2 or 3 staff): approves clubs and reads the monthly report.

Main functions: club registration and approval, event publishing/rescheduling/cancellation, browsing, registration, cancellation, reminders, check-in, attendance, monthly report.

Limitations: command-line interface only; CSV files instead of a database; weak or overloaded Wi-Fi at the door (about 1 Mbps, 200 arrivals in 10 minutes); the e-mail service and the ITC student directory are external systems that the team does not control.

### 1.4 Definitions        (at least 8 terms)
| Term | Definition |
|------|------------|
| Club | A student club of ITC, with a name, category, description, leader and a `ClubStatus` (`Pending`, `Approved`, `Rejected`). |
| Event | An activity published by an approved club, with title, start date and time, location, capacity and description. |
| Student | A person with an ITC student ID confirmed by the student directory. |
| Registration | The link between one student and one event, with a `RegistrationStatus` (`Registered`, `Cancelled`, `CheckedIn`, `Waitlisted`). |
| Capacity | The maximum number of active registrations for an event. |
| Active registration | A registration whose status is `Registered` or `CheckedIn`. |
| Check-in | Marking a `Registered` student as present at the door, which sets `CheckedIn`. |
| Organiser | A club leader or helper who performs check-in and sees attendance for the club's own events. |
| Cancellation deadline | 24 hours before the event start; cancelling at exactly 24 h is allowed. |
| Waiting list | A queue for full events (`Waitlisted`); not in release 1. |
| Monthly activity report | A per-club summary of events, registrations and attendance for one calendar month. |
| PII | Personal data: student ID, name, e-mail, phone, club membership, attendance. |

## 2 References            (lab01 to lab04 files, ISO/IEC/IEEE 29148:2018)
- ISO/IEC/IEEE 29148:2018, Requirements engineering
- ISO/IEC 25010:2023, Product quality model
- lab01/problem-statement.md, lab01/stakeholder.md
- lab02/quality-scenarios.md (QAS-01 to QAS-06)
- lab03/data-inventory.md, lab03/retention-rules.md, lab03/privacy-notice.md
- lab04/iteration-plan.md
- lab05/interview-script.md, lab05/interview-notes.md, lab05/requirements.md, lab05/conflicts.md (C1 to C3)

## 3 Specific requirements
### 3.1 External interfaces   (CLI commands, CSV or JSON files)
**Command line.** Exit codes: `0` success, `1` finished with skipped input lines, `2` unusable input or usage error.

| Command | Purpose | Status |
|---------|---------|--------|
| `clubhub list-events [events.csv]` | List events sorted by start time; default file `data/events.csv` | Implemented |
| `clubhub purge` | Delete or aggregate personal data per retention rules | Planned |
| register, cancel, check-in, report, reschedule-event commands | Names to be decided in Sprint 1 and 2 | Planned |

**Files.**
- `data/events.csv`: header `id,title,start,location,capacity`; `start` is `YYYY-MM-DD HH:MM`.
- `students.csv`, `memberships.csv`, `registrations.csv`: as named in `lab03/retention-rules.md`; columns to be fixed when the data model is implemented.

**External systems.** E-mail service (sends confirmations, reminders, and event reschedule/cancellation notices); ITC student directory (confirms that a student ID exists and returns name and e-mail).

### 3.2 Functions
- FR-01 The system shall register a club with a unique name, category, description and leader student ID, and set its status to `Pending`.
  Priority: Must · Source: N-01, UR-01 · Verification: test
- FR-02a The system shall let an administrator set a `Pending` club to `Approved` or `Rejected`.
  Priority: Must · Source: N-01, N-05, UR-02 · Verification: test
- FR-02b The system shall record the new club status after every approval or rejection.
  Priority: Must · Source: N-01, N-05, UR-02 · Verification: test
- FR-03 The system shall accept an event (title, start date and time, location, capacity greater than 0, description) only from a club with status `Approved`.
  Priority: Must · Source: N-01, N-10, N-13, UR-03, Q5 · Verification: test
- FR-04 The system shall list all published events of approved clubs in chronological order, each with title, date and time, location, remaining seats (showing `FULL · join waiting list` when 0 seats remain), 24-hour cancellation deadline (`start - 24 h`), and description.
  Priority: Must · Source: N-02, N-14, UR-04, CR-001, CR-002 · Verification: test
- FR-05 The system shall reject a registration for an event whose start time is not later than the current time.
  Priority: Must · Source: N-03, N-11, UR-05 · Verification: test
- FR-06 The system shall reject a registration when the number of active registrations equals the event capacity.
  Priority: Must · Source: N-03, N-11, UR-05, Q6 · Verification: test
- FR-07 The system shall reject a registration when the student already has an active registration for the same event.
  Priority: Must · Source: N-03, N-11, UR-05 · Verification: test
- FR-08a The system shall accept a cancellation only when start time minus current time is at least 24 hours (exactly 24 h is accepted, 24 h minus 1 s is rejected).
  Priority: Must · Source: N-04, N-11, N-12, UR-06, Q3 · Verification: test
- FR-08b The system shall free one seat as soon as a cancellation is accepted.
  Priority: Must · Source: N-04, N-11, N-12, UR-06, Q3 · Verification: test
- FR-09a The system shall set a `Registered` student's registration to `CheckedIn` when an organiser checks that student in.
  Priority: Must · Source: N-06, UR-07, Q2 · Verification: test
- FR-09b The system shall reject a second check-in of the same student with the message "Already checked in".
  Priority: Must · Source: N-06, UR-07 · Verification: test
- FR-10 The system shall show the organiser the number of registered, checked-in and remaining seats for an event.
  Priority: Must · Source: N-06, UR-07, Q4 · Verification: test
- FR-11a The system shall send a reminder e-mail 24 hours before the start to every student with a `Registered` registration.
  Priority: Should · Source: N-14, UR-08, Q10 · Verification: test
- FR-11b The system shall send the reminder by SMS only to students who opted in with a phone number.
  Priority: Should · Source: N-14, UR-08, Q10, Q11 · Verification: test
- FR-12 The system shall produce a monthly report with, for each club, the number of events, registrations and checked-in students.
  Priority: Must · Source: N-05, N-13, UR-09, Q7 · Verification: test
- FR-13a The system shall store clubs, events, students, memberships and registrations in CSV files.
  Priority: Must · Source: N-01, UR-03, UR-09 · Verification: inspection
- FR-13b The system shall prefix any exported cell starting with `=`, `+`, `-` or `@` so a spreadsheet does not run it as a formula.
  Priority: Must · Source: N-13, UR-09 · Verification: test
- FR-14 The system shall send a confirmation e-mail to the student's e-mail address after a registration is accepted.
  Priority: Must · Source: Brief (e-mail service), UR-05, Q11 · Verification: test
- FR-15 The system shall provide a `purge` command that deletes or aggregates personal data according to the retention rules in lab03/retention-rules.md.
  Priority: Must · Source: Lab-03 retention rules, UR-11 · Verification: test
- FR-16a The system shall allow a club leader of an `Approved` club to reschedule (change the start date and time) or cancel a published event that has not yet started.
  Priority: Should · Source: Q12 (interview-notes.md) · Verification: test
- FR-16b The system shall send a notification e-mail to every student with a `Registered` registration when an event is rescheduled or cancelled.
  Priority: Should · Source: Q12 (interview-notes.md) · Verification: test

### 3.3 Usability (interaction capability)
- NFR-03 A first-time student user shall complete event discovery and registration in `<= 5` taps and `<= 60 s` without assistance (`>= 9 out of 10` test users succeeding on the first attempt); the planned mobile/web UI shall persist authenticated sessions without repeated login, display body text at `>= 16 px`, show only concise participant fields (name, masked student ID, status) on organiser lists, meet WCAG 2.2 Level AA (`>= 4.5:1` text contrast, `>= 3:1` UI contrast, `>= 24x24` CSS px targets), and CLI status output shall honour `NO_COLOR` / `--no-color` without relying on colour alone.
  Priority: Must · Category: Interaction capability · Source: Lab-02 QAS-03, UR-11, Q10 · Verification: test & inspection

### 3.4 Performance
- NFR-02a During a peak of 200 arrivals in 10 minutes (20 check-ins per minute) over a 1 Mbps connection, the system shall confirm at least 95 % of check-ins within 1.0 second (exceeding the client's `< 20 s` per-student door target from Q8).
  Priority: Must · Source: UR-10, Lab-02 QAS-02, Q8 · Verification: test

### 3.5 Reliability
- NFR-01a After a crash, the system shall be back in service within 5 minutes.
  Priority: Must · Source: UR-11, Lab-02 QAS-01 · Verification: demonstration
- NFR-01b The system shall be available at least 99.5 % of each calendar month.
  Priority: Should · Source: UR-11, Lab-02 QAS-01 · Verification: analysis
- NFR-01c If a crash interrupts a write, the system shall roll back the incomplete write so that 0 club, event or registration records are corrupted.
  Priority: Must · Source: UR-11, Lab-02 QAS-01 · Verification: test
- NFR-02b When the connection drops, the system shall keep recording check-ins locally on the organiser's phone or tablet and upload them, oldest first, once the connection returns, with 0 check-ins lost.
  Priority: Must · Source: UR-10, Lab-02 QAS-02, Q9 · Verification: test

### 3.6 Security and privacy   (from the lab03 data inventory)
- NFR-04 The system shall block a client that sends more than 100 requests per minute and shall alert an administrator within 5 minutes of the block.
  Priority: Must · Source: UR-11, Lab-02 QAS-04 · Verification: test
- NFR-07 The system shall show the full studentId only to the administrator and to the owning student, show it masked (for example e2******7) in organiser lists and logs, delete it when the account is deleted, and remove it from backups within 30 days.
  Priority: Must · Source: UR-11, Lab-03 studentId, Q11 · Verification: test
- NFR-08 The system shall show a student's name only to organisers (for check-in), administrators and the owning student, and delete it when the account is deleted.
  Priority: Must · Source: UR-11, Lab-03 name · Verification: test
- NFR-09 The system shall show a student's email only to the owning student and administrators, never write it to logs or organiser exports, and delete it when the account is deleted.
  Priority: Must · Source: UR-11, Lab-03 email, Q11 · Verification: test
- NFR-10 The system shall collect phone only after an explicit opt-in, show it on no screen, make it readable only by the reminder sender, and delete it on withdrawal, after 6 months without a registration or check-in, or 6 months after graduation.
  Priority: Must · Source: UR-11, C1, Lab-03 phone, Q11 · Verification: test
- NFR-11 The system shall show clubMemberships only to the owning student, their club leader and administrators, and delete the membership row when the student leaves the club.
  Priority: Must · Source: UR-11, Lab-03 clubMemberships · Verification: test
- NFR-12 The system shall show club leaders only event headcounts, show per-student check-ins only to administrators, and replace per-student check-in records by per-event totals at the end of each semester (week 15).
  Priority: Must · Source: UR-11, Lab-03 attendance, Q4 · Verification: test
- NFR-13 The system shall collect facultyAndYear only by opt-in, show club leaders only aggregated figures, and delete it when the student clears it or the account is deleted.
  Priority: Should · Source: UR-11, Lab-03 facultyAndYear · Verification: test

### 3.7 Design constraints
- DC-01 The core shall be written in C++20, in namespace clubhub, using the class and enum names of the brief (Club, Event, Student, Registration, RegistrationService, ClubStatus, RegistrationStatus).
- DC-02 The project shall build with CMake (cmake -S . -B build) with the layout CMakeLists.txt, src/, include/clubhub/, tests/.
- DC-03 Data shall be stored in CSV files; there shall be no database server.
- DC-04 The user interface for release 1 shall be a command-line program.
- NFR-05 Adding a new RegistrationStatus shall take less than 2 person-days, change fewer than 4 files in include/clubhub/ and src/, and change 0 CLI entry-point files.
  Priority: Should · Source: UR-11, Lab-02 QAS-05 · Verification: inspection
- NFR-06 The project shall build with 0 errors on Windows, macOS and Ubuntu Linux, with setup taking under 2 hours.
  Priority: Should · Source: UR-11, Lab-02 QAS-06 · Verification: demonstration

## 4 Verification             (method per requirement id)
| Id | Method | How |
|----|--------|-----|
| FR-01, FR-02a/b, FR-03 | test | Unit tests for ClubStatus changes and publish refusal for a Pending club |
| FR-04 | test | Load data/events.csv; check order and fields |
| FR-05, FR-06, FR-07 | test | One test each: past event, full event, duplicate registration |
| FR-08a, FR-08b | test | Tests at 24 h, 24 h minus 1 s and 24 h plus 1 s; seat count after cancel |
| FR-09a, FR-09b, FR-10 | test | Check-in of registered, unregistered and already checked-in student; counts |
| FR-11a, FR-11b, FR-14 | test | Fake e-mail/SMS sender records what was sent and to whom |
| FR-12 | test | Fixed data for one month; compare report totals |
| FR-13a | inspection | Open the CSV files after a run |
| FR-13b | test | Export cells starting with =, +, -, @ |
| FR-15 | test | Run purge on test data; use the "how to verify" column of lab03/retention-rules.md |
| FR-16a, FR-16b | test | Reschedule/cancel a future event and verify fake e-mail sender notifies all Registered students |
| NFR-01a, NFR-02a, NFR-03 | demonstration/test | Load script for 200 check-ins; usability test with 10 students; crash and restart; `NO_COLOR` unit test |
| NFR-01b | analysis | Uptime log over the month |
| NFR-01c, NFR-02b, NFR-04, NFR-07 to NFR-13 | test | As written in each requirement |
| NFR-05, NFR-06, DC-01 to DC-04 | inspection/demonstration | Code review; clean build on three systems |

## 5 Appendices
### 5.1 Assumptions and dependencies
- Release 1 does not call the real ITC student directory; students come from a local students.csv whose IDs are assumed valid.
- The e-mail service is reachable when confirmations, reminders, and event-change notices are sent.
- The device clock of the organiser's phone or tablet is correct enough to order offline check-ins.
- Priorities in this SRS align with the MoSCoW decision recorded in `lab05/backlog.csv`.
- Dependencies: rapidcsv and GoogleTest (see THIRD_PARTY_NOTICES.md).

### 5.2 Glossary
| Abbreviation | Meaning |
|--------------|---------|
| SRS | Software requirements specification |
| UR / FR / NFR | User / functional / non-functional requirement |
| QAS | Quality attribute scenario (Lab-02) |
| DC | Design constraint |
| CLI | Command-line interface |
| PII | Personal data (see 1.4) |
| MoSCoW | Must / Should / Could / Won't priority scheme |