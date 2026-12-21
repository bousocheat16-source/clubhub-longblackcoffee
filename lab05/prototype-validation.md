# Prototype validation · ITC Club Hub
Version 1.0 · 2026-12-15 · Team longblackcoffee
Prototype baseline: SRS v1.0 (`lab05/srs.md`), tested before applying CR-001 and CR-002.

## Tasks for participants
1. **Task 1 — Register for an event:** Starting at `#events`, find *Arduino 101* and complete registration.
2. **Task 2 — Try to register for a full event:** Starting at `#events`, open *Hackathon kickoff* and see what options are available when no seats remain.
3. **Task 3 — Cancel a registration:** After registering, locate your active booking and cancel it.

## Think-aloud instructions
- Say out loud what you are looking for, what you expect each link to do, and anything that surprises or slows you down.
- We are testing the flow and requirements, not you. There are no wrong clicks.
- The observer stays silent unless you are stuck for more than 60 seconds.

## What the observer records
- Exact participant quotes (especially questions about rules, deadlines, or capacity).
- Hesitations, misclicks, or back-navigation loops.
- Elapsed wall-clock time (in seconds) per task from first click to completion.

## Session notes (external students, not in team `longblackcoffee`)

- **U1** (External student, 2026-12-15, observer: Be Sovanntheavathana):
  - Task 1 (`28 s`): Opened *Arduino 101*, paused 6 s before clicking *Register*, asked *"Until when can I cancel if my lab runs late?"*
  - Task 2 (`14 s`): Clicked *Hackathon kickoff*, said *"Good, it says FULL, though I wasn't sure if there was a waitlist before clicking."*
  - Task 3 (`70 s`): Returned to `#events` twice looking for a cancellation link before spotting *My registrations*; said *"I expected Cancel right on the confirmation screen too."*
- **U2** (External student, 2026-12-15, observer: Be Sovanntheavathana):
  - Task 1 (`34 s`): Read room and remaining seats, hesitated 8 s, asked *"Until when can I cancel?"* before clicking *Register*.
  - Task 2 (`21 s`): Did not notice `FULL` on the first scan and clicked straight in; said *"Put whether there's a waiting list right on the event list line."*
  - Task 3 (`41 s`): Used *My registrations* from the top bar and clicked *Cancel registration*.

## Findings

| # | Finding | User | Severity | Affects | Action |
|---|---------|------|----------|---------|--------|
| F1 | Both users asked "until when can I cancel?" before registering | U1, U2 | Major | FR-04, FR-08a, US-01, US-03 | CR-001: display the computed 24-hour cancellation deadline (`start - 24 h`) in event listings/details |
| F2 | U2 did not notice the event was full until after clicking | U2 | Minor | FR-04, FR-06, US-01, US-10 | CR-002: display `FULL · join waiting list` explicitly when remaining seats equal `0` |
| F3 | Task "cancel" took 70 s: "my registrations" was hard to find | U1 | Minor | NFR-03 | No requirement change; design note for Lab-06 to keep a direct link to active registrations on confirmation |