# SRS review · ITC Club Hub · Team ISE-4G

| Item | Value |
|------|-------|
| SRS reviewed | `lab05/srs.md` v0.1 (2026-12-09), Team ISE-4G |
| Reviewing team | Team longblackcoffee (Bou Socheat, Leng Choulita, Sron Lyfang, Sarim Sereyboth, Be Sovanntheavathana) |
| Review date | 2026-12-15 |
| Method | Lab-05 10-point SRS checklist (ISO/IEC/IEEE 29148:2018) |

**Strengths:** every FR and NFR has a source and a verification method; the NFRs carry numbers (60 s, 500 ms, 2 s, 3 s); the privacy table has purpose, access and retention columns; five out-of-scope items are listed.

## Checklist

| # | Check | Yes/No | Findings |
|---|-------|--------|----------|
| 1 | Every requirement has a unique id and a source | No | FR ids and sources do not match `requirements.md` (F-03); PR-01 to PR-03 exist only in a source column, PR-02 is shared by two fields (F-12) |
| 2 | Unambiguous: no weak words | No | "if needed", "standard exit codes", "structured text output", "special cases" (F-08, F-10, F-11, F-17) |
| 3 | Singular: one "shall" per requirement | No | FR-08 (reject and display), NFR-02 (three rules), NFR-05 (outcome and design) (F-07, F-14, F-15) |
| 4 | Testable: a test or inspection can pass or fail | No | "deleted or anonymised", undefined 12-month start, no statistic for timings, no role mechanism (F-09, F-10, F-13) |
| 5 | Complete: errors and boundaries covered | No | No FR for publish, update, list, monthly report, purge, access control; missing error and boundary cases (F-02, F-05, F-06) |
| 6 | Consistent: no two requirements contradict | No | FR-04 Must vs FR-06 Should; email field vs out-of-scope email; open decisions vs FR-05; id clash with `requirements.md` (F-03, F-04, F-11, F-16) |
| 7 | Feasible: C++20 CLI in two sprints | Yes | Scope is realistic; only the role mechanism needs a design decision (F-09) |
| 8 | Every NFR has a measure and a load or condition | No | NFR-03, NFR-04 and NFR-06 lack reference hardware, statistic or data size (F-13) |
| 9 | Each personal data field has visibility and retention | No | Visibility given for all four fields, but retention is either/or and its start date is undefined (F-10, F-11) |
| 10 | Scope lists what is out of scope | Yes | Section 1.2 lists five items |

## Findings

| id | Location | Characteristic violated | Finding | Suggestion | Severity |
|----|----------|-------------------------|---------|------------|----------|
| F-01 | Whole document vs starter | Completeness (template conformance) | Uses its own sections 1 to 8. The starter requires 2 References, 3.1 to 3.7, a per-id Section 4 and 5 Appendices (assumptions, glossary). NFRs, privacy and constraints are not under 3.3 to 3.7, and references sit in the definitions table. | Restructure to the starter headings; add a Section 4 table with one row per requirement id. | Major |
| F-02 | Section 3 vs 1.2, 6 | Complete | Scope and CLI list publishing, updating and listing events, monthly reports, role-restricted attendee lists and `data purge`, but Section 3 has only FR-01 to FR-09 and none of these. `requirements.md` has FR-02, 03, 10, 11, 15, 16, 17 for them. NFR-04 (monthly report) and PR-01 to PR-03 (purge) have no FR to verify. | Add one "shall" FR per missing function, each with Priority, Source and Verification. | Major |
| F-03 | FR ids and Source column vs `requirements.md` | Unique id and source / Consistent | The same id means different things: `requirements.md` FR-04 is "reject past registration", `srs.md` FR-04 is "waiting list". Sources also differ: FR-01 (create event) cites UR-01, but `requirements.md` has UR-01 as "student sees all events" and create event as UR-03. | Use one FR numbering across both files, correct the sources, and update `traceability.csv`. | Major |
| F-04 | FR-04 vs FR-06 | Consistent | FR-04 (join waiting list) is Must, FR-06 (promote from waiting list) is Should; `requirements.md` makes the waiting list Should. A Must queue that may never be served is contradictory. | Give both the same priority and match `requirements.md`. | Major |
| F-05 | FR-07, FR-08 | Complete | Only the registered and already-checked-in cases are covered. Nothing for an unregistered, cancelled or waiting-list student, an unknown student ID or event, or a check-in outside a time window. | Add an FR for rejection with an error for each case and define the check-in window. | Major |
| F-06 | FR-01, FR-02, FR-05 | Complete (boundaries) | FR-01: no rule for duplicate event ID, deadline after start time, or invalid capacity message. FR-02: start time equal to now is undefined. FR-05: nothing for a request at or after the deadline, and the 24 h default from `requirements.md` is absent. | State error behaviour and the exact boundary ("at or after the deadline is rejected"), plus the 24 h default. | Major |
| F-07 | FR-08 | Singular | One shall with two obligations: reject the check-in and display the original timestamp. | Split into FR-08a (reject) and FR-08b (display original timestamp). | Minor |
| F-08 | FR-09 | Unambiguous / Testable | "no-show count" is undefined (registered minus checked in? are cancelled or waiting-list students counted?). No behaviour for an unknown event or zero registrations. Verified by "Demonstration" although the output is numeric and checkable. | Define no-show and total registrations in 1.4; add the error and empty cases; change verification to Test. | Minor |
| F-09 | Section 5 "authorised role flag/token", 2.2, 6 | Testable / Feasible | Access rules depend on roles (Club leader, Organiser, Administrator), but no requirement says how the CLI identifies a role. SSO is out of scope, so PR-02 cannot be tested. | Add a requirement for role identification (e.g. `--role` and a token in a local config) and for the failed-authorisation message. | Major |
| F-10 | Section 5 retention column, `data purge` | Unambiguous / Testable | "Deleted or anonymised" is an either/or, so a test cannot fail. "Older than 12 months" does not say from which date (event date, registration date). No rule for who runs the purge or how often. | Choose one action per field, define the start of the 12 months (e.g. event date), and state the purge trigger. | Major |
| F-11 | Section 5 "ITC email address" vs 1.2 out of scope, PR-04 | Consistent | Purpose is "contact students if needed", but email notifications are out of scope, no FR collects or uses the address, and PR-04 demands minimisation. The same gap applies to the full name field. | Remove the field, or add an FR that collects and uses it and give a concrete purpose. | Major |
| F-12 | Section 5 | Unique id / Singular | The privacy table has no "shall" statements. PR-01 to PR-03 appear only in the source column, PR-02 covers two fields, and nothing has its own id per rule. | Write PR-01 etc. as separate "The system shall…" statements, one per field and rule. | Minor |
| F-13 | NFR-03, NFR-04, NFR-06 | Measure and condition | No reference machine or storage, no statistic (max, mean, 95th percentile) and no number of runs. NFR-06 gives no data size for the restart. | Add e.g. "on <reference laptop>, 95th percentile over 30 runs, data files with 500 registrations". | Major |
| F-14 | NFR-01, NFR-02 | Testable / Singular | NFR-01 gives no number of participants or pass rule. NFR-02 bundles three rules (single line, cause and format, non-zero exit) and is verified by inspection although tests can check it. | State sample size and pass rule; split NFR-02; change its verification to Test. | Minor |
| F-15 | NFR-05 | Singular | Mixes the outcome (0 corrupted records) with the design (temp file and rename). "Unexpected termination" has no defined failure points. | Keep the outcome in the NFR, move the temp-and-rename approach to constraints, and define kill points (before write, during, before rename). | Minor |
| F-16 | Section 8 open issues vs C-03, Section 6, FR-05 | Consistent / Unambiguous | JSON vs CSV is still undecided (Section 6 already names `.json` files), and whether Club leaders may override the deadline is open, which changes FR-05. A v1.0 baseline should not carry these. | Decide both and update C-03, Section 6 and FR-05 accordingly. | Major |
| F-17 | Section 6 | Complete / Unambiguous | "structured text output" and "standard exit codes" are vague. Commands have no arguments, no exit codes beyond 0 and non-zero, and no JSON/CSV field names. No commands for publish, update or attendee list. | Add a table: command, arguments, output, exit codes, and file schema. | Major |
| F-18 | 1.3 Definitions | Unambiguous | Administrator, Active registration, No-show, Release 1.0, PII and FIFO are used but not defined. The table also mixes terms and file references. | Add the terms to the glossary and move references to Section 2. | Minor |
| F-19 | Header and 1.x "Source baseline" | Consistent | The SRS is dated 2026-12-09 yet says it derives from `requirements.md` v0.1, which is dated 2026-12-14. | Fix the dates or the baseline reference. | Minor |

## Resolution and re-review

| Finding ids | Change made / reason not changed | Re-reviewer and date | Result |
|-------------|----------------------------------|----------------------|--------|
| F-01 to F-19 | Pending author response | Pending | Open |
