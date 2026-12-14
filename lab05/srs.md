# ITC Club Hub · Software Requirements Specification
Structure adapted from ISO/IEC/IEEE 29148:2018

| Version | Date | Author | Change |
|---------|------|--------|--------|
| 0.1 | 2026-10-12 | Team longblackcoffee | First draft from requirements.md |
| 1.0 | 2026-12-14 | Team longblackcoffee | Completed introduction, interfaces, NFRs, verification matrix, and glossary |

## 1 Introduction

### 1.1 Purpose
This Software Requirements Specification (SRS) defines the functional behaviour, quality attributes, privacy constraints, and verification criteria for **ITC Club Hub (Release 1)**. It serves as the baseline agreement between the client (TA / Instructor acting as Club President and Organiser) and Development Team `longblackcoffee` for UML modelling (`Lab-06`), C++20 implementation (`Sprint 1`–`Sprint 2`), and acceptance testing.

### 1.2 Scope
- **In scope (Release 1 — C++20 core & CLI + planned web/PWA UI):**
  - Student club registration (`Pending` status) and administrator approval/rejection (`Approved` / `Rejected`).
  - Event creation and chronological listing for `Approved` clubs only.
  - Student event registration enforcing positive capacity, no duplicate registrations, and future start times.
  - Student registration cancellation enforcing the 24-hour cutoff (`start - now >= 24h`) and immediate seat release.
  - Venue door check-in (`Registered` → `CheckedIn`), duplicate scan rejection, and live attendance counts.
  - Automated 24-hour advance reminders (email for registered students; SMS only for students who opted in).
  - Monthly activity reporting with aggregated attendance counts per club.
  - CSV file persistence with formula-injection protection and GDPR/Lab-03 data minimisation, masking, and retention rules.
- **Out of scope (Release 1):**
  - Online ticket payments or club membership fee collection.
  - Campus room booking and facility scheduling (handled externally by ITC administration).
  - Real-time in-app group chat (clubs use existing Telegram channels).
  - Direct integration with the live ITC student database (simulated via local CSV datasets in Release 1).

### 1.3 Product overview
- **User classes:**
  - **Student:** Discovers upcoming events from approved clubs, registers for seats, cancels at least 24 hours before start, and manages optional SMS/profile preferences.
  - **Club Leader:** Registers a new club for admin approval and publishes events once the club is `Approved`.
  - **Event Organiser:** Checks registered students in at the venue door and monitors live registered, checked-in, and remaining seat counts.
  - **Administrator:** Approves or rejects pending clubs, generates monthly activity reports across all clubs, and executes retention purges (`clubhub purge`).
- **Limitations:** Release 1 delivers the core domain logic and accessible CLI in C++20 backed by CSV files (`data/*.csv`), while the web/PWA interface is modelled in Figma (`ADR-001`). Offline door check-in requires syncing the event roster before entering areas without venue Wi-Fi.

### 1.4 Definitions
- **Approved Club:** A student club reviewed and set to `Approved` by an Administrator, granting permission to publish events.
- **Pending Club:** A newly submitted club awaiting Administrator review; cannot publish events yet.
- **Active Registration:** A student booking in status `Registered` (or `CheckedIn`) that occupies one seat toward an event's capacity.
- **Checked-In (`CheckedIn`):** Terminal registration state recorded when an Event Organiser scans or verifies a registered student at the event door.
- **Cutoff Window (`24 h`):** The minimum lead time (`start - now >= 24h`) required for a student to cancel an active registration.
- **CSV Injection:** A spreadsheet vulnerability where exported cells starting with `=`, `+`, `-`, or `@` are executed as formulas unless prefixed with `'`.
- **PII (Personally Identifiable Information):** Data identifying an individual student (`studentId`, `name`, `email`, `phone`, `clubMemberships`, `attendance`, `facultyAndYear`).
- **Masking:** Partial redaction of identifiers on screens and logs (e.g., `e20990417` rendered as `e2******7`).
- **Pseudonymisation:** Replacing direct student identifiers with a keyed one-way hash when computing repeat attendance statistics so individuals are not exposed.
- **MoSCoW:** Prioritisation classification separating requirements into *Must*, *Should*, *Could*, and *Won't* have for Release 1.

## 2 References
- `lab01/problem-statement.md` (v0.1) and `lab01/stakeholder.md` (v0.1)
- `lab02/adr-001-application-type.md` (v1.0), `lab02/context-diagram.mmd`, and `lab02/quality-scenarios.md` (v1.0)
- `lab03/data-inventory.md` (v2.0), `lab03/retention-rules.md`, `lab03/cli-output-rules.md`, `lab03/accessibility-checklist.md` (v0.1), and `lab03/licence-decision.md`
- `lab04/iteration-plan.md` and `lab04/v-model-trace.md`
- `lab05/interview-script.md` (v0.1), `lab05/requirements.md` (v1.0), and `lab05/conflicts.md` (v1.0)
- ISO/IEC/IEEE 29148:2018 — *Systems and software engineering — Life cycle processes — Requirements engineering*
- ISO/IEC 25010:2023 — *Systems and software Quality Requirements and Evaluation (SQuaRE) — Product quality model*
- W3C Web Content Accessibility Guidelines (WCAG) 2.2 Level AA

## 3 Specific requirements

### 3.1 External interfaces
- **Command-Line Interface (CLI):**
  - Invoked via `clubhub <command> [arguments] [--no-color]` (e.g., `list-events`, `register`, `cancel`, `checkin`, `approve-club`, `report`, `purge`).
  - Formats all dates and times in ISO 24-hour format (`YYYY-MM-DD HH:MM`).
  - Prints status labels in brackets (`[REGISTERED]`, `[CANCELLED]`, `[CHECKED IN]`, `[WAITLISTED]`), disables ANSI colours when `NO_COLOR` is set or `--no-color` is passed, writes errors (`what`, `why`, `Next step`) to `std::cerr`, and returns non-zero exit codes (`1` or `2`) on failure.
- **File / CSV Storage Interfaces:**
  - UTF-8 comma-separated files stored under `data/` (`clubs.csv`, `events.csv`, `students.csv`, `memberships.csv`, `registrations.csv`), parsed cleanly with both LF (`\n`) and CRLF (`\r\n`) line endings.
- **Planned External Services (Context Diagram):**
  - **E-mail Service:** Delivers registration confirmations, cancellation notices, and 24-hour reminders.
  - **SMS Gateway (Opt-In):** Delivers 24-hour SMS reminders strictly for students with active SMS consent.
  - **ITC Student Directory:** Validates student IDs during account setup.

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
- **Dependencies:** C++20 compiler (GCC 13+, Clang 16+, or MSVC 19.38+), CMake `>= 3.28`, `googletest v1.17.0` (BSD-3-Clause), and `rapidcsv v9.09` (BSD-3-Clause).
- **Assumptions:** Organisers sync the event roster over campus Wi-Fi before moving to a door area with weak connectivity; system clocks on server and CLI hosts are synchronised via NTP.

### 5.2 Glossary
- **CLI:** Command-Line Interface (`clubhub` executable).
- **GDPR:** General Data Protection Regulation (principles applied in `lab03/data-inventory.md`).
- **PWA:** Progressive Web App capable of offline caching via Service Workers and IndexedDB.
- **SRS:** Software Requirements Specification.
- **UR / FR / NFR:** User Requirement / Functional Requirement / Non-Functional Requirement.