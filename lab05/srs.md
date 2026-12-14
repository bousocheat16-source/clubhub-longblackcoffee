# ITC Club Hub · Software Requirements Specification
Structure adapted from ISO/IEC/IEEE 29148:2018

| Version | Date | Author | Change |
|---------|------|--------|--------|
| 0.1 | 2026-12-14 | Leng Choulita | First draft from requirements.md |

## 1 Introduction

### 1.1 Purpose
This document specifies what ITC Club Hub shall do and the qualities it shall have in release 1. It is written for the team (to build and test), the Product Owner (to accept the work), the instructor acting as client (to confirm it), and the partner team that reviews it.

### 1.2 Scope              (in scope / out of scope)
ITC Club Hub lets student clubs of the Institute of Technology of Cambodia register, publish events, and manage registration, check-in and attendance. Release 1 is the C++20 core with a command-line front end and CSV file storage.

In scope:
- Club registration and administrator approval
- Event publishing by approved clubs
- Browsing events, registering and cancelling (24-hour rule)
- Reminders, door check-in, attendance counts
- Monthly activity report
- Privacy and retention rules for student data

Out of scope for release 1:
- Online payments and membership fees
- Room booking and campus facility scheduling
- In-app chat between members
- Waiting list for full events (Should, deferred to Sprint 2 if capacity allows)
- Sharing student phone numbers with sponsors or any third party
- Graphical web or mobile user interface (the course models it, but release 1 builds the CLI core)
- Storing passwords (identity comes from the ITC student directory)

### 1.3 Product overview   (users, main functions, limitations)
Users:
- **Student** (about 3,000): browses events, registers, cancels, receives reminders.
- **Club leader**: registers the club and publishes events.
- **Organiser** (leader or helper): checks students in at the door and sees attendance.
- **Administrator** (Student Affairs Office, 2 or 3 staff): approves clubs and reads the monthly report.

Main functions: club registration and approval, event publishing, browsing, registration, cancellation, reminders, check-in, attendance, monthly report.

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
- lab05/requirements.md, lab05/conflicts.md (C1 to C3)
  
## 3 Specific requirements
### 3.1 External interfaces   (CLI commands, CSV or JSON files)
**Command line.** Exit codes: `0` success, `1` finished with skipped input lines, `2` unusable input or usage error.

| Command | Purpose | Status |
|---------|---------|--------|
| `clubhub list-events [events.csv]` | List events sorted by start time; default file `data/events.csv` | Implemented |
| `clubhub purge` | Delete or aggregate personal data per retention rules | Planned |
| register, cancel, check-in, report commands | Names to be decided in Sprint 1 and 2 | Planned |

**Files.**
- `data/events.csv`: header `id,title,start,location,capacity`; `start` is `YYYY-MM-DD HH:MM`.
- `students.csv`, `memberships.csv`, `registrations.csv`: as named in `lab03/retention-rules.md`; columns to be fixed when the data model is implemented.

**External systems.** E-mail service (sends confirmations and reminders); ITC student directory (confirms that a student ID exists and returns name and e-mail).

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
  Priority: Should · Source: N-14, UR-08 · Verification: test
- FR-11b The system shall send the reminder by SMS only to students who opted in with a phone number.
  Priority: Should · Source: N-14, UR-08 · Verification: test
- FR-12 The system shall produce a monthly report with, for each club, the number of events, registrations and checked-in students.
  Priority: Must · Source: N-05, N-13, UR-09 · Verification: test
- FR-13a The system shall store clubs, events, students, memberships and registrations in CSV files.
  Priority: Must · Source: N-01, UR-03, UR-09 · Verification: inspection
- FR-13b The system shall prefix any exported cell starting with `=`, `+`, `-` or `@` so a spreadsheet does not run it as a formula.
  Priority: Must · Source: N-13, UR-09 · Verification: test
- FR-14 The system shall send a confirmation e-mail to the student's e-mail address after a registration is accepted.
  Priority: Must · Source: Brief (e-mail service), UR-05 · Verification: test
- FR-15 The system shall provide a `purge` command that deletes or aggregates personal data according to the retention rules in lab03/retention-rules.md.
  Priority: Must · Source: Lab-03 retention rules, UR-11 · Verification: test
  
### 3.3 Usability (interaction capability)
- NFR-03 A first-time student user shall complete event discovery and registration in `<= 5` taps and `<= 60 s` without assistance (`>= 9 out of 10` test users succeeding on the first attempt), the planned UI shall meet WCAG 2.2 Level AA (`>= 4.5:1` text contrast, `>= 3:1` UI contrast, `>= 24x24` CSS px targets), and CLI status output shall honour `NO_COLOR` / `--no-color` without relying on colour alone.
  Category: Interaction capability · Source: Lab-02 QAS-03, UR-11 · Verification: test & inspection

### 3.4 Performance
- NFR-02 During peak door arrival (`200` arrivals in `10 minutes` over `1 Mbps` venue Wi-Fi), the system shall process and confirm `>= 95 %` of check-ins within `<= 1.0 s` (`>= 20` check-ins/min per door) and queue scans locally offline when Wi-Fi drops.
  Category: Performance efficiency · Source: Lab-02 QAS-02, UR-10 · Verification: test

### 3.5 Reliability
- NFR-01 The system shall restore service within `< 5 minutes` after a crash, maintain monthly availability `>= 99.5 %`, and roll back incomplete writes so `0` club or user records are corrupted.
  Category: Reliability · Source: Lab-02 QAS-01, UR-11 · Verification: test & analysis

### 3.6 Security and privacy
- NFR-04 The system shall block `100 %` of unauthorised scraping requests (`0` PII records leaked), revoke malicious tokens within `<= 1.5 s`, and alert administrators within `<= 5 minutes`.
  Category: Security · Source: Lab-02 QAS-04, UR-11 · Verification: demonstration
- NFR-07 (`studentId`): The system shall display full `studentId` only to the administrator and the owning student, mask it (`e2******7`, or `***` for `<= 3` chars) for organisers and logs, and delete it upon account deletion (and from backups within `30 days`).
  Category: Security · Source: Lab-03 studentId, UR-11 · Verification: test
- NFR-08 (`name`): The system shall display student `name` only to event organisers (for door check-in), administrators, and the owning student, mask it for others, and delete it upon account deletion.
  Category: Security · Source: Lab-03 name, UR-11 · Verification: test
- NFR-09 (`email`): The system shall display student `email` only to the owning student and administrators (never in logs or organiser CSV exports) and delete it upon account deletion.
  Category: Security · Source: Lab-03 email, UR-11 · Verification: test
- NFR-10 (`phone`): The system shall keep `phone` strictly optional (collected only via explicit opt-in), hide it from all user screens (readable only by the reminder sender), and delete it immediately on withdrawal, after `6 months` of inactivity, or `6 months` after graduation.
  Category: Security · Source: Lab-03 phone, C1, UR-11 · Verification: test
- NFR-11 (`clubMemberships`): The system shall restrict `clubMemberships` visibility to the owning student, their club leader, and administrators, and delete the membership row immediately when the student leaves the club.
  Category: Security · Source: Lab-03 clubMemberships, UR-11 · Verification: test
- NFR-12 (`attendance`): The system shall expose only aggregated event headcounts to club leaders (individual check-ins visible only to administrators) and purge per-student check-in records at the end of each semester (`week 15`), retaining only club totals.
  Category: Security · Source: Lab-03 attendance, UR-11 · Verification: test
- NFR-13 (`facultyAndYear`): The system shall keep `facultyAndYear` optional (opt-in), expose only aggregated department statistics to club leaders (full value to owning student and administrator), and delete it immediately when cleared by the student or upon account deletion.
  Category: Security · Source: Lab-03 facultyAndYear, UR-11 · Verification: test

### 3.7 Design constraints
- NFR-05 Adding a new registration status (such as a waiting list) shall require `< 2 person-days`, touch `< 4` core files in `include/clubhub/` and `src/`, and require `0` changes to CLI/UI entry-point files.
  Category: Maintainability · Source: Lab-02 QAS-05, UR-11 · Verification: inspection
- NFR-06 The C++20 core (`-std=c++20` with `/W4` or `-Wall -Wextra -Wpedantic`) and CMake (`>= 3.28`) build using pinned `FetchContent` dependencies (`googletest v1.17.0`, `rapidcsv v9.09`, MIT/BSD-3-Clause licences) shall compile with `0` errors and achieve `100 %` feature parity across Windows, macOS, and Ubuntu Linux within `< 2 hours` of setup.
  Category: Flexibility · Source: Lab-02 QAS-06, UR-11 · Verification: demonstration

## 4 Verification

| Req ID | Verification Method | Planned Verification / GoogleTest Case |
|--------|---------------------|----------------------------------------|
| FR-01 | Test | `ClubService_SubmitsPendingClubRegistration` |
| FR-02a | Test | `ClubService_ApprovesOrRejectsPendingClub` |
| FR-02b | Test | `ClubService_PersistsUpdatedClubStatus` |
| FR-03 | Test | `EventService_PublishesOnlyForApprovedClub` |
| FR-04 | Test | `EventService_ListsApprovedEventsChronologically` |
| FR-05 | Test | `RegistrationService_RejectsPastEvent` |
| FR-06 | Test | `RegistrationService_RejectsWhenEventFull` |
| FR-07 | Test | `RegistrationService_RejectsDuplicateRegistration` |
| FR-08a | Test | `CancellationPolicy_AllowsAtOrBefore24Hours` |
| FR-08b | Test | `RegistrationService_FreesSeatOnCancellation` |
| FR-09a | Test | `CheckInService_SetsStatusToCheckedIn` |
| FR-09b | Test | `CheckInService_RejectsDuplicateCheckIn` |
| FR-10 | Test | `CheckInService_ReportsLiveAttendanceCounts` |
| FR-11a | Test | `ReminderService_SendsEmail24HoursBeforeStart` |
| FR-11b | Test | `ReminderService_SendsSmsOnlyWhenOptedIn` |
| FR-12 | Test | `ReportService_GeneratesMonthlyClubActivityReport` |
| FR-13a | Inspection | `CsvRepository_StoresEntitiesInCsvFiles` + inspection of `data/*.csv` |
| FR-13b | Test | `CsvExporter_NeutralisesFormulaPrefixes` |
| NFR-01 | Test & Analysis | `CsvRepository_RollsBackIncompleteWrite` + watchdog recovery check |
| NFR-02 | Test | `CheckInService_QueuesOfflineAndConfirmsUnderOneSecond` |
| NFR-03 | Test & Inspection | `ConsoleOutput_HonoursNoColorEnvironmentVariable` + WCAG 2.2 AA audit |
| NFR-04 | Demonstration | Rate-limit / access-control security check (`<= 1.5 s` revocation) |
| NFR-05 | Inspection | Lab-06 UML review + Sprint 2 waiting-list diff (`< 4` core files) |
| NFR-06 | Demonstration | GitHub Actions CI matrix build and CTest run on Windows, macOS, and Ubuntu |
| NFR-07 | Test | `PrivacyMasker_MasksStudentIdForOrganisersAndLogs` |
| NFR-08 | Test | `PrivacyMasker_RestrictsStudentNameVisibility` |
| NFR-09 | Test | `PrivacyMasker_ExcludesEmailFromOrganiserExport` |
| NFR-10 | Test | `StudentProfile_KeepsPhoneOptionalAndDeletesOnWithdrawal` |
| NFR-11 | Test | `MembershipService_DeletesMembershipOnLeave` |
| NFR-12 | Test | `ReportService_AggregatesAttendanceAndPurgesAfterWeek15` |
| NFR-13 | Test | `ReportService_AggregatesOptionalFacultyAndYear` |

## 5 Appendices

### 5.1 Assumptions and dependencies
- Release 1 does not call the real ITC student directory. Students are read from a local `students.csv`, and the IDs in it are assumed to be valid. Connecting the directory is future work.
- The e-mail service is reachable when confirmations and reminders are sent; the system does not retry beyond what FR-11a and FR-14 state.

### 5.2 Glossary
- **CLI:** Command-Line Interface (`clubhub` executable).
- **GDPR:** General Data Protection Regulation (principles applied in `lab03/data-inventory.md`).
- **PWA:** Progressive Web App capable of offline caching via Service Workers and IndexedDB.
- **SRS:** Software Requirements Specification.
- **UR / FR / NFR:** User Requirement / Functional Requirement / Non-Functional Requirement.