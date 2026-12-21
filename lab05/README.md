# Lab-05 · Requirement Engineering
Version 1.1 · 2026-12-15 · Team longblackcoffee

## Files

| File | Content |
|------|---------|
| `interview-script.md` | Script of the 20-minute client elicitation interview with Club President and Organiser |
| `interview-notes.md` | Timestamped notes from the client interview with direct quotes, quantified adjectives, and open-question answers |
| `raw-needs.csv` | Extracted raw stakeholder needs (`N-01`–`N-18`) with stakeholder role, source question, type guess, and conflict notes |
| `requirements.md` | Classified user requirements (`UR-01`–`UR-11`), functional requirements (`FR-01`–`FR-13`), ISO/IEC 25010 NFRs (`NFR-01`–`NFR-13`), and rejected/deferred needs |
| `conflicts.md` | Stakeholder conflict analysis and client-approved resolutions for `C1` (phone), `C2` (24-hour cancellation), and `C3` (club-level publishing approval) |
| `user-stories.md` | User story cards (`US-01`–`US-15`) with Gherkin acceptance scenarios covering all roles, business rules, and a 3-story INVEST check |
| `use-case-register.md` | Full textual use case (`UC-02 Register for an event`) with main success scenario, alternative flows, postconditions, and Mermaid flowchart |
| `srs.md` | Software Requirements Specification (`v1.0` baseline and `v1.1` after CR-001/CR-002) adapted from ISO/IEC/IEEE 29148:2018 |
| `srs-review.md` | Peer-review findings (`R-01`–`R-08`) recorded against the partner team's SRS using the 10-point quality checklist |
| `backlog.csv` | Prioritised product backlog with MoSCoW classes, planning-poker story points (max 8 SP), business value (1–5), sprint assignment, FR mapping, and Must GitHub issue links (`#11`–`#19`) |
| `traceability.csv` | Requirements traceability matrix covering all 36 FR and NFR rows (`FR-01`–`FR-15`, `NFR-01a`–`NFR-13`) with sources, user stories, design elements (`TBD (Lab-06)`), planned GoogleTest names, and gap status |
| `README.md` | Record of Lab-05 deliverables, reused inputs, Must share calculation, value-vs-effort quadrant chart, traceability gaps, and change log |
| `prototype/index.html` | Clickable five-screen HTML prototype (`#events`, `#event-e01`, `#confirm-e01`, `#event-e02`, `#my-registrations`) |
| `prototype-validation.md` | Think-aloud usability validation script, two external participant walkthroughs (`U1`, `U2`), and findings table (`F1`–`F3`) |
| `change-requests/CR-001.md` | Approved change request to display the 24-hour cancellation deadline (`start - 24 h`) before registration (`FR-04`, `FR-08a`) |
| `change-requests/CR-002.md` | Approved change request to display `FULL · join waiting list` when 0 seats remain (`FR-04`, `FR-06`) |

## Inputs reused

| Input | File | Version, tag or commit |
|-------|------|------------------------|
| Stakeholders | `lab01/stakeholder.md` | `2e46bdb` |
| Problem statement | `lab01/problem-statement.md` | `c35c08a` |
| Team charter | `lab01/team-charter.md` | `af0b599` |
| Quality attribute scenarios | `lab02/quality-scenarios.md` | `e40e94c` |
| Context diagram | `lab02/context-diagram.mmd` | `12cd870` |
| Application type (ADR-001) | `lab02/adr-001-application-type.md` | `0f35f89` |
| Personal data inventory | `lab03/data-inventory.md` | `3d34fc9` |
| Retention rules | `lab03/retention-rules.md` | `02d7a95` |
| CLI output & accessibility rules | `lab03/cli-output-rules.md`, `lab03/accessibility-checklist.md` | `9590d8e` |
| Iteration plan (Weeks 5–14) | `lab04/iteration-plan.md` | `58faff7` |
| V-model trace (`REQ-12`) | `lab04/v-model-trace.md` | `0a93d7f` |

## Backlog

Must share: **30 SP / 54 SP = 55.6 %** (limit 60 %)

- **Must:** 30 SP across 9 stories (`US-01`–`US-09`, linked to GitHub issues `#11`–`#19`); no story exceeds 8 SP.
- **Should:** 18 SP across 4 stories (`US-10`–`US-13`).
- **Could:** 6 SP across 2 stories (`US-14`–`US-15`).
- **Won't:** 24 SP across 3 out-of-scope stories (`US-16`–`US-18`, excluded from the Must share denominator).
- **Sprint 1 ordering (20 SP):** High-value, low-to-medium effort `Must` stories from the *Do first* quadrant plus core event registration — `US-01`, `US-03`, `US-04`, `US-02`, `US-05`, `US-06`, `US-08`.
- **Sprint 2 ordering (10 SP Must + up to 18 SP Should):** Higher-effort `Must` stories (`US-07`, `US-09`) followed by `Should` stories (`US-10`, `US-13`, `US-11`, `US-12`) as sprint capacity allows.

```mermaid
quadrantChart
    title Must and Should stories: value vs effort
    x-axis Low effort --> High effort
    y-axis Low value --> High value
    quadrant-1 Plan carefully
    quadrant-2 Do first
    quadrant-3 Fill in later
    quadrant-4 Defer
    US-01 Browse events: [0.25, 0.96]
    US-03 Cancel registration: [0.37, 0.96]
    US-04 Publish event: [0.39, 0.91]
    US-02 Register for event: [0.63, 0.95]
    US-05 Submit club: [0.24, 0.81]
    US-06 Approve club: [0.26, 0.76]
    US-08 Safe CSV storage: [0.38, 0.80]
    US-07 Door check-in: [0.62, 0.82]
    US-09 Monthly report: [0.64, 0.77]
    US-10 Waiting list: [0.95, 0.80]
    US-13 Filter events: [0.25, 0.60]
    US-11 Event reminder: [0.38, 0.60]
    US-12 Offline check-in: [0.63, 0.60]
```

*(Coordinates use `x = points / 8` and `y = value / 5`, with slight offsets of `±0.01–0.04` where stories share identical ratios so labels remain legible.)*

## Traceability gaps

Rows in `lab05/traceability.csv` without a mapped user story or GoogleTest unit test are marked `gap`:

- **NFR-01a, NFR-01b, NFR-01c** (`Lab-02 QAS-01`, reliability / crash recovery, availability & rollback): No single user story (`story_ids` is `-`). Rollback of incomplete writes (`NFR-01c`) is covered by planned unit test `CsvRepository_RollsBackIncompleteWrite`, while `< 5 min` recovery (`NFR-01a`) and `>= 99.5 %` monthly availability (`NFR-01b`) require operational/system testing rather than a single user story.
- **NFR-04** (`Lab-02 QAS-04`, security / rate limiting & admin alerting): No user story and no GoogleTest unit test (`-`). Verified via security review and access-control checks outside the C++20 CLI unit test suite.
- **NFR-05** (`Lab-02 QAS-05`, maintainability / adding a registration status in `< 2` person-days and `< 4` files): No user story and no GoogleTest unit test (`-`). Verified during Lab-06 UML architecture review and Sprint 2 waiting-list implementation (`US-10`).
- **NFR-06** (`Lab-02 QAS-06`, flexibility / cross-platform C++20 CMake parity on Windows, macOS, Ubuntu Linux): No user story and no GoogleTest unit test (`-`). Verified by the GitHub Actions CI build matrix across operating systems.

## Change log

| Date | Version | What changed | Who |
|------|---------|--------------|-----|
| 2026-12-15 | 1.1 | Added `prototype/index.html`, `prototype-validation.md`, `CR-001.md`, and `CR-002.md`; applied CR-001 and CR-002 to `srs.md` (`srs-v1.1`), synced `traceability.csv` (36 rows), linked Must issues (`#11`–`#19`) in `backlog.csv`, and listed all 16 Lab-05 files in `README.md` | Scrum Master (Be Sovanntheavathana), PO (Bou Socheat) & Team longblackcoffee |
| 2026-12-14 | 1.0 | Added `backlog.csv` (MoSCoW, planning-poker points, sprints), `traceability.csv` (FR/NFR rows with planned GoogleTest names and gaps), and `README.md` (files table, reused inputs, Must share, quadrant chart, gaps, change log) | Product Owner (Bou Socheat) & Team longblackcoffee |