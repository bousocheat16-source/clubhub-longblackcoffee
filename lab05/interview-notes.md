# Interview notes · ITC Club Hub
Version 1.0 · 2026-12-14 · Team longblackcoffee
Date: 2026-12-14 · Duration: 20 min
Client role(s) played: Club President, Event Organiser (TA / Instructor)
Interviewer: Bou Socheat (Product Owner) · Note-taker: Be Sovanntheavathana · Time-keeper: Be Sovanntheavathana
Participants: Bou Socheat, Be Sovanntheavathana, Leng Choulita, Sarim Sereyboth, Sron Lyfang

## Q1 (Bou Socheat) — Last event walkthrough
- Client: "We posted the workshop flyer on Telegram, collected sign-ups in a Google Form, and printed a sheet for the door. We also want to publish on the same day once our club is approved, not wait a week for every event."
- Quantified detail: Typical club runs **3 to 4 events per month**; waiting for per-event approval currently takes **5 to 7 days**.

## Q2 (Bou Socheat) — What goes wrong today
- Client: "Students register twice with different links, rooms overflow when people do not cancel, and we lose track of who actually showed up. Some clubs also asked about taking small fees, though most workshops are free."

## Q3 (Be Sovanntheavathana) — Tracking registrations, cancellations, and attendance
- Client: "We copy rows between three spreadsheets. Last-minute cancellations are messy—we need a clear cutoff before we print badges and order snacks."
- Quantified detail: Organisers prepare badges and snacks **24 to 48 hours** before start; "last-minute" means **less than 24 hours** before the event.

## Q4 (Be Sovanntheavathana) — Post-event attendance summary
- Client: "Right after the doors close, I want to know how many registered students really came and export a clean summary without re-typing names."

## Q5 (Leng Choulita) — Setting event capacity
- Client: "We match the room limit—for example **40 seats** in J603—and we cannot exceed it. Students also should not be able to sign up twice or for an event that already started."

## Q6 (Leng Choulita) — Overbooked or under-attended events
- Client: "When an event fills up, students message us asking for a waiting list in case someone cancels. Other times **15 out of 40** registered students do not show up because there is no reminder or clear cancellation rule."
- Quantified detail: "Many no-shows" = roughly **30% to 40%** of sign-ups when no reminder is sent.

## Q7 (Sarim Sereyboth) — Monthly activity report for ITC administration
- Client: "Student Affairs wants a monthly count per club: how many events we ran, how many students registered, and how many actually checked in."

## Q8 (Sarim Sereyboth) — Door check-in speed target (Quality: Speed)
- Client: "At the door it has to be quick—scan or type the ID, beep, next student."
- Probing ("You said *quick*: how many seconds is quick?"): "**About 1 second** per student. At peak we get **200 students in 10 minutes** at one entrance."

## Q9 (Sron Lyfang) — Organiser devices and hall Wi-Fi drops (Quality: Offline)
- Client: "Organisers use their own Android or iPhone at the door. Hall Wi-Fi drops all the time—check-in must keep working offline and upload once the signal comes back."

## Q10 (Sron Lyfang) — Event reminders and ease of use (Quality: Usability)
- Client: "Students miss events because announcements get buried in chat. Send a reminder **24 hours before** the event, and keep sign-up simple enough that a new student finishes in **under 60 seconds** without asking for help."

## Q11 (Bou Socheat) — Student personal data needed (Personal Data)
- Client: "We need student ID, name, and email. As an organiser, I also want every student's phone number to call no-shows."
- Conflict noted: Mandatory phone number conflicts with `lab03/data-inventory.md` (phone is optional opt-in only) — logged as `C1` in `lab05/conflicts.md`.

## Q12 (Whole team) — Wrap-up: what we should have asked
- Client: "Ask whether we need in-app chat or room booking—we do not for release 1; Telegram and the admin office already handle those. Just make sure CSV exports do not break in Excel."

## Top 3 needs confirmed at wrap-up
1. One place for students to browse approved club events, register within capacity, and cancel up to 24 hours ahead.
2. Fast (~1 second) door check-in that keeps working when hall Wi-Fi drops and gives live headcounts.
3. Monthly aggregated attendance report for ITC administration while respecting student data privacy.

## Open questions
*(Sent to the client via team channel / GitHub issue labelled `question` on 2026-12-14.)*

1. **Question:** Should the cancellation deadline be 24 hours before start (Brief) or 48 hours before start (Organiser preference)?
   - **Client answer (2026-12-14):** Keep **24 hours** before start (`start - now >= 24h`) as the compromise between flexibility and headcount planning (`C2`).
2. **Question:** Can phone numbers stay strictly optional (opt-in for 24-hour SMS reminders) if email handles confirmations and reminders?
   - **Client answer (2026-12-14):** Yes—keep phone optional and hidden from organiser screens; email covers standard reminders (`C1`).
3. **Question:** Does ITC administration need to pre-approve every single event, or only approve the club once?
   - **Client answer (2026-12-14):** Approve the **club** once (`Pending` -> `Approved`); approved clubs can publish events on the same day with monthly reporting oversight (`C3`).