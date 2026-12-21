# Conflicts · ITC Club Hub
Version 1.0 · 2026-12-14 · Team longblackcoffee

## C1 · Phone number: mandatory or optional
- **Positions:**
  - *Organiser:* "Make the phone number mandatory, we must be able to call no-shows."
  - *Student representative (and Lab-03 data inventory):* "The phone number stays optional; collect only what is needed."
- **Interests:**
  - *Organiser:* Wants reliable event turnout, fewer wasted seats/materials, and a way to reach registered students if an event changes last minute.
  - *Student representative:* Wants low sign-up friction and protection of personal contact details against unwanted calls or leaks (GDPR data minimisation).
- **Options:**
  - *(a)* Make `phone` mandatory for every registration and display it on the organiser's check-in roster.
  - *(b)* Keep `phone` strictly optional (opt-in only for 24-hour SMS reminders), use mandatory university `email` for booking confirmations/updates, and rely on the 24-hour cancellation rule (`FR-08`) plus attendance tracking (`FR-09`) to manage no-shows.
  - *(c)* Collect `phone` as mandatory during account creation, but hide it from organisers unless the student misses two events.
- **Decision:** **Option (b)** — Keep `phone` strictly optional and opt-in only for automated 24-hour SMS reminders; never display `phone` to organisers.
- **Rationale:** Core registration, confirmations, and last-minute schedule notices already work reliably over mandatory student `email` (`NFR-09`). Enforcing a mandatory phone number violates GDPR data minimisation, Cavoukian's *Full Functionality (positive-sum)* principle, and our Lab-03 data inventory (`phone` is opt-in and never shown on screen).
- **Requirements created or changed:** `FR-11` (optional SMS/email reminder without blocking registration), `NFR-10` (strictly optional opt-in `phone`, hidden from screens, auto-purged on withdrawal or 6 months of inactivity/graduation).
- **Agreed by:** Client (TA / Instructor), 2026-12-14

---

## C2 · Cancellation deadline: until event start or 48 hours before
- **Positions:**
  - *Club president:* "Let students cancel until the event starts; flexibility attracts people."
  - *Organiser:* "Close cancellation 48 hours before; we order food and print badges two days ahead."
- **Interests:**
  - *Club president:* Wants high student sign-up rates without fear of penalty if a class or schedule changes.
  - *Organiser:* Needs an accurate headcount before locking in catering, room setup, and printed materials so seats and supplies are not wasted.
- **Options:**
  - *(a)* Allow cancellation right up to the event start time (`0 hours` cutoff).
  - *(b)* Close cancellation `48 hours` before the event start time.
  - *(c)* Close cancellation `24 hours` before the event start time (`start - now >= 24h`), matching the case-study brief business rule (`REQ-12`).
- **Decision:** **Option (c)** — Set the cancellation cutoff at **24 hours before the event start time** (`start - now >= 24h`, where `exactly 24h` is allowed and `24h - 1s` is rejected).
- **Rationale:** A 24-hour cutoff balances both interests: students retain flexibility up to the day before the event, while organisers receive a locked headcount one full day ahead to finalise materials and free cancelled seats—and it directly matches the domain rule already specified in the brief and verified in `CancellationPolicy.hpp`.
- **Requirements created or changed:** `UR-06`, `FR-08` (`start - now >= 24h` cancellation rule and immediate seat release).
- **Agreed by:** Client (TA / Instructor), 2026-12-14

---

## C3 · Event publishing: pre-approval per event or same-day publish by approved clubs
- **Positions:**
  - *Administrator:* "I want to approve every event before it becomes visible."
  - *Club leaders:* "We must be able to publish on the same day; approval takes a week."
- **Interests:**
  - *Administrator:* Wants accountability, campus policy compliance, and prevention of spam or unverified student groups posting public events.
  - *Club leaders:* Need agility to announce urgent workshops, guest talks, or club meetings on the same day without waiting days for manual review.
- **Options:**
  - *(a)* Require manual administrator approval for every individual event before it becomes visible to students.
  - *(b)* Allow any unverified user or club to publish events immediately with no approval step.
  - *(c)* Require one-time administrator approval of the **club** (`Pending` → `Approved`), and allow any `Approved` club's leader to publish events immediately (same day) while logging all published events in the administrator's monthly activity report.
- **Decision:** **Option (c)** — Gate publishing at the **club level** (only `Approved` clubs can publish events, per the brief), allowing approved club leaders to publish events immediately on the same day with full audit visibility for the administrator.
- **Rationale:** Approving the club once prevents unauthorised groups from spamming students while eliminating the multi-day bottleneck for routine events. The administrator retains full oversight via club approval (`FR-02`) and the monthly activity report (`FR-12`).
- **Requirements created or changed:** `UR-01`, `UR-02`, `UR-03`, `FR-01`, `FR-02`, `FR-03` (only approved clubs can publish events immediately), `FR-12` (administrator oversight report).
- **Agreed by:** Client (TA / Instructor), 2026-12-14