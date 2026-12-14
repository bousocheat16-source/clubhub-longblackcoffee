# Requirements (classified) · ITC Club Hub
Version 1.0 · 2026-12-14 · Team longblackcoffee

## User requirements

| UR | Statement | Needs | Type |
|----|-----------|-------|------|
| UR-01 | A club leader can register a new student club and submit it for administration approval. | N-01 | F |
| UR-02 | An administrator can review pending club registrations and approve or reject them. | N-01, N-05 | F |
| UR-03 | A club leader of an approved club can create and publish events with title, date/time, location, capacity, and description. | N-01, N-10, N-13 | F |
| UR-04 | A student can browse all upcoming events across approved clubs in one place. | N-02, N-14 | F |
| UR-05 | A student can register for an upcoming event that still has available seats. | N-03, N-11 | F |
| UR-06 | A student can cancel an existing registration up to 24 hours before the event starts. | N-04, N-11, N-12 | F |
| UR-07 | An event organiser can check in registered students at the door and view real-time attendance counts. | N-06 | F |
| UR-08 | A student who opted in can receive an event reminder 24 hours before the event starts. | N-14 | F |
| UR-09 | An administrator can generate a monthly activity report summarising events and attendance across clubs. | N-05, N-13 | F |
| UR-10 | Door check-in confirms each scan rapidly and continues operating when venue Wi-Fi drops. | N-07, N-08 | NF |
| UR-11 | The system handles traffic spikes reliably, protects student personal data, and remains easy to use, modify, and port across platforms. | N-09 | NF |

## System requirements

### Functional requirements (`FR-xx`)

| Id | Requirement | Refines | Category |
|----|-------------|---------|----------|
| FR-01 | The system shall allow a club leader to submit a club registration containing a unique club name, category, description, and leader student ID with initial status `Pending`. | UR-01 | - |
| FR-02 | The system shall allow an administrator to approve or reject a `Pending` club registration and record the updated club status. | UR-02 | - |
| FR-03 | The system shall allow a club leader to publish an event (title, start date and time, location, positive capacity, and description) only if the club's status is `Approved`. *(Brief rule 5)* | UR-03 | - |
| FR-04 | The system shall list all published events from approved clubs with title, date and time, location, remaining seats, and description, sorted chronologically. | UR-04 | - |
| FR-05 | The system shall allow a student to register for an event only when the event start time is strictly in the future relative to the current time. *(Brief rule 4)* | UR-05 | - |
| FR-06 | The system shall reject any registration attempt when the number of active registrations equals the event's maximum capacity. *(Brief rule 1)* | UR-05 | - |
| FR-07 | The system shall reject any registration attempt if the same student ID already holds an active registration for that event. *(Brief rule 2)* | UR-05 | - |
| FR-08 | The system shall allow a student to cancel an active registration if and only if at least 24 hours remain before the event's scheduled start time (`start - now >= 24h`), freeing one seat immediately upon cancellation. *(Brief rule 3; C2 decision)* | UR-06 | - |
| FR-09 | The system shall allow an organiser to check in a registered student at the event door, updating the registration status to `CheckedIn` and rejecting duplicate check-ins with a clear warning. | UR-07 | - |
| FR-10 | The system shall display live counts of registered, checked-in, and remaining seats for an active event to the event organiser. | UR-07 | - |
| FR-11 | The system shall generate a 24-hour advance event reminder via email (or SMS if the student explicitly opted in) without blocking registration for students who decline optional contact fields. *(C1 decision)* | UR-08 | - |
| FR-12 | The system shall generate a monthly activity report for the administrator showing total events held, registrations, and aggregated attendance counts per club. | UR-09 | - |
| FR-13 | The system shall persist clubs, events, students, memberships, and registrations in structured CSV files and neutralise formula-triggering prefixes (`=`, `+`, `-`, `@`) on CSV export. | UR-03, UR-09 | - |

### Non-functional requirements (`NFR-xx` · ISO/IEC 25010:2023)

Includes all six Lab-02 Quality Attribute Scenarios (`QAS-01`–`QAS-06`) and privacy/retention rules for every retained personal data field in the Lab-03 data inventory.

| Id | Requirement | Refines / Source | Category |
|----|-------------|------------------|----------|
| NFR-01 | The system shall restore service within `< 5 minutes` after a crash, maintain monthly availability `>= 99.5 %`, and roll back incomplete writes so `0` club or user records are corrupted. | UR-11 (`Lab-02 QAS-01`) | Reliability |
| NFR-02 | During peak door arrival (`200` arrivals in `10 minutes` over `1 Mbps` venue Wi-Fi), the system shall process and confirm `>= 95 %` of check-ins within `<= 1.0 s` (`>= 20` check-ins/min) and queue scans locally offline when Wi-Fi drops. | UR-10 (`Lab-02 QAS-02`) | Performance efficiency |
| NFR-03 | A first-time student user shall complete event discovery and registration in `<= 5` taps and `<= 60 s` without assistance, with at least `9 out of 10` test users succeeding on the first attempt, and CLI status output shall honour `NO_COLOR`. | UR-11 (`Lab-02 QAS-03`) | Interaction capability |
| NFR-04 | The system shall block `100 %` of unauthorised scraping requests (`0` PII records leaked), revoke malicious tokens within `<= 1.5 s`, and alert administrators within `<= 5 minutes`. | UR-11 (`Lab-02 QAS-04`) | Security |
| NFR-05 | Adding a new registration status (such as a waiting list) shall require `< 2 person-days`, touch `< 4` core files in `include/clubhub/` and `src/`, and require `0` changes to CLI/UI entry-point files. | UR-11 (`Lab-02 QAS-05`) | Maintainability |
| NFR-06 | The C++20 core and CMake build shall compile with `0` errors and achieve `100 %` feature parity across Windows, macOS, and Ubuntu Linux within `< 2 hours` of setup. | UR-11 (`Lab-02 QAS-06`) | Flexibility |
| NFR-07 | **Privacy (`studentId`):** The system shall display full `studentId` only to the administrator and the owning student, mask it (`e2******7`) for organisers and logs, and delete it upon account deletion (and from backups within `30 days`). | UR-11 (`Lab-03 studentId`) | Security |
| NFR-08 | **Privacy (`name`):** The system shall display student `name` only to event organisers (for door check-in), administrators, and the owning student, mask it for others, and delete it upon account deletion. | UR-11 (`Lab-03 name`) | Security |
| NFR-09 | **Privacy (`email`):** The system shall display student `email` only to the owning student and administrators (never in logs or organiser CSV exports) and delete it upon account deletion. | UR-11 (`Lab-03 email`) | Security |
| NFR-10 | **Privacy (`phone`):** The system shall keep `phone` strictly optional (collected only via explicit opt-in), hide it from all user screens (readable only by the reminder sender), and delete it immediately on withdrawal, after `6 months` of inactivity, or `6 months` after graduation. *(C1 decision)* | UR-11 (`Lab-03 phone`) | Security |
| NFR-11 | **Privacy (`clubMemberships`):** The system shall restrict `clubMemberships` visibility to the owning student, their club leader, and administrators, and delete the membership row immediately when the student leaves the club. | UR-11 (`Lab-03 clubMemberships`) | Security |
| NFR-12 | **Privacy (`attendance`):** The system shall expose only aggregated event headcounts to club leaders (individual check-ins visible only to administrators) and purge per-student check-in records at the end of each semester (`week 15`), retaining only club totals. | UR-11 (`Lab-03 attendance`) | Security |
| NFR-13 | **Privacy (`facultyAndYear`):** The system shall keep `facultyAndYear` optional (opt-in), expose only aggregated department statistics to club leaders (full value to owning student and administrator), and delete it immediately when cleared by the student or upon account deletion. | UR-11 (`Lab-03 facultyAndYear`) | Security |

## Rejected or deferred needs

| Need | Reason |
|------|--------|
| Online ticket payments / membership fee collection (from Q2/Q4 probing) | Out of scope for Release 1; ITC student club workshops in the brief are free and payment gateway integration adds PCI compliance overhead. |
| Room booking & campus facility scheduling (from Lab-01 stakeholder table) | Out of scope; room allocation is handled separately by the ITC administration office before an organiser enters the location string. |
| In-app real-time group chat between members | Out of scope for the C++20 CLI core; clubs already coordinate announcements via existing Telegram channels. |
| Waiting list for full events (`Should` feature in brief) | Deferred to Sprint 2 (`UR-05` / `QAS-05`) if sprint capacity permits after all `Must` registration and check-in rules pass CI. |
| Exporting raw student phone numbers to third-party sponsors | Rejected; violates GDPR purpose limitation and Lab-03 data minimisation rules (`phone` is used solely for opt-in event reminders). |