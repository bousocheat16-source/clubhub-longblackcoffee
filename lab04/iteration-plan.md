# ITC Club Hub · Iteration Plan (Weeks 5–14) · Team longblackcoffee

```mermaid
gantt
  title ITC Club Hub · iteration plan weeks 5 to 14
  dateFormat YYYY-MM-DD
  axisFormat %d %b
  tickInterval 1week
  weekday monday
  excludes weekends

  section Requirements
    Elicitation interview with the client :req1, 2026-11-16, 5d
    SRS and product backlog               :req2, after req1, 5d

  section Models
    UML diagrams                          :mod1, 2026-11-30, 5d

  section Checkpoint
    Midterm exam week                     :crit, exam, 2026-12-07, 5d
    Checkpoint 1                          :milestone, cp1, 2026-12-11, 0d

  section Sprint 1
    Sprint 1 planning                     :milestone, s1_plan, 2026-12-14, 0d
    Sprint 1 development                  :s1_dev, 2026-12-14, 10d
    Sprint 1 review and retrospective     :milestone, s1_rev, 2026-12-25, 0d

  section Sprint 2
    Sprint 2 planning                     :milestone, s2_plan, 2026-12-28, 0d
    Sprint 2 development                  :s2_dev, 2026-12-28, 10d
    Sprint 2 review and retrospective     :milestone, s2_rev, 2027-01-08, 0d

  section Hardening
    Hardening and feature freeze (bug fixes only) :hard1, 2027-01-11, 5d

  section Submission
    Submission and demo                   :milestone, sub1, 2027-01-18, 0d

  section Labs
    Lab-05                                :lab5, 2026-11-16, 10d
    Lab-06                                :lab6, 2026-11-30, 5d
    Lab-07                                :lab7, 2026-12-07, 5d
    Lab-08                                :lab8, 2026-12-14, 5d
    Lab-09                                :lab9, 2026-12-21, 5d
    Lab-10                                :lab10, 2026-12-28, 5d
    Lab-11                                :lab11, 2027-01-11, 5d
```

## Iteration goals and capacity

Team capacity uses the 5-member fallback of 6 hours per person per week (since `lab01/team-charter.md` does not specify weekly hours), with 20% reserved for planning, reviews, and retrospectives:
**2-week sprint capacity** = `5 members × 6 h/week × 2 weeks × 0.8 = 48 h` (~12 small stories at 4 h each).

| Iteration | Weeks | Goal | Candidate features | Capacity | Exit criterion |
|-----------|-------|------|--------------------|----------|----------------|
| Requirements | 5–6 | Capture and agree on all Club Hub rules, user stories, and quality targets with the client. | Client interview, `lab05/srs.md`, prioritised product backlog (all 5 business rules + privacy/a11y rules). | `5 × 6 × 2 × 0.8 = 48 h` | TA signs off on the SRS and initial product backlog. |
| Models | 7 | Define the domain structure and behaviour in UML before coding begins. | Use-case, class (`Club`, `Event`, `Student`, `Registration`, `RegistrationService`), and sequence diagrams in `lab06/`. | `5 × 6 × 1 × 0.8 = 24 h` | All UML diagrams reviewed by teammates and aligned with the SRS. |
| Checkpoint 1 | 8 | Complete the midterm exam and validate requirements and models with the client. | Midterm exam week (no sprint coding); Checkpoint 1 review of SRS, UML models, and walking skeleton. | Exam week (review only) | Checkpoint 1 feedback logged as backlog updates for Sprint 1. |
| Sprint 1 | 9–10 | A student can browse upcoming events, register, and cancel safely from the CLI with CSV persistence. | Club registration & approval, publish events (approved clubs only), browse events, register (capacity, no duplicates, no past events), cancel (24-hour rule), CSV storage via `rapidcsv`. | `5 × 6 × 2 × 0.8 = 48 h` | All Sprint 1 Must stories demoed to the TA, PRs approved, and GoogleTest suite 100% green in CI. |
| Sprint 2 | 11–12 | Organisers can check students in at the door and administrators can generate the monthly activity report. | Door check-in & attendance tracking, monthly activity report (pseudonymised counts), event reminder output, waiting list (Should feature, if capacity allows). | `5 × 6 × 2 × 0.8 = 48 h` | All Sprint 2 stories demoed to the TA, regression tests 100% green in CI, retrospective completed. |
| Hardening | 13 | Stabilise the application under feature freeze so the final demo has zero regressions. | Bug fixes only, edge-case & CSV-injection testing, CLI accessibility check (`NO_COLOR`), documentation and `CHANGELOG.md` update. | `5 × 6 × 1 × 0.8 = 24 h` | Feature freeze respected, zero open critical/high bugs, clean build and 100% CTest pass. |
| Submission | 14 | Deliver the final tagged release and demonstrate ITC Club Hub end to end. | Final repository tag (`v1.0`), live CLI demo of all Must features, final project submission. | Demo & handover | Tagged release submitted and live demo completed for the TA. |

## Capacity plausibility check
- **Sprint 1 (48 h):** 6 core Must stories (club approval, event publishing, browsing, registration, 24-hour cancellation, CSV repository wiring) at ~6–8 h each fit cleanly within 48 net hours.
- **Sprint 2 (48 h):** 3 Must stories (door check-in, attendance tracking, monthly report) take ~32 h, leaving ~16 h for reminders and the Should-have waiting list—which can be deferred cleanly if needed without risking the Week 14 deadline.