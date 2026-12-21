# Interview notes · ITC Club Hub
Version 1.0 · 2026-12-16 · Team longblackcoffee
Date: 2026-12-16 · Duration: 20 min
Client role(s) played: Club President, Organiser
Interviewer: Bou Socheat (Product Owner) · Note-taker: Leng Choulita / Be Sovanntheavathana · Time-keeper: Be Sovanntheavathana
Participants: Bou Socheat, Be Sovanntheavathana, Leng Choulita, Sarim Sereyboth, Sron Lyfang

## Context

### Q1 (Bou Socheat) — Last event walkthrough
- Client: "We did it on social media to announce the event, and when participants want to join, they have to comment on the event post and drop their name along with their phone number. When the event comes, they need to verify their registration using phone number and name. After the event ends, we request feedback from participants, ask if we can contact them later for new events, and check participant statistics sorted by career (student or employee)."

### Q2 (Bou Socheat) — What usually goes wrong today
- Client: "It takes very long to find verification of a user; we have to scroll long in the comments to see if they registered. From experience, we list down name and phone number in a list, then verify. It takes **1 minute** to find a guest."
- Quantified adjective: *"very long"* = **1 minute per guest** to verify registration.

### Q3 (Be Sovanntheavathana) — Tracking registrations, cancellations, and attendance
- Client: "We use social media for registration, but for cancellation there is no tracking because we cannot."

## Needs

### Q4 (Be Sovanntheavathana) — Post-event attendance summary
- Client: "The number of attendance is counted manually on paper and shared to members by Telegram."

### Q5 (Leng Choulita) — Deciding event capacity
- Client: "Decide by room availability—available chairs and seats. For competitions, count by ranks (place two or three) that can join, depending on how important and big the event is."

### Q6 (Leng Choulita) — Overbooked or under-attended events
- Client: "We find we need to request a bigger room if available. If no room is available, we take seats from the next-door room. If also not available, some guests need to stand. But we try to prevent that, so we promise the guest to join the next event and let them go back."

### Q7 (Sarim Sereyboth) — Monthly activity report for ITC administration
- Client: "Note down on paper or Telegram group and combine them into one group and send to the event organiser. It takes **2 or 3 days** to make the report."
- Quantified detail: Manual report preparation takes **2 to 3 days**.

### Q8 (Sarim Sereyboth) — Door check-in speed target (Quality: Speed)
- Client: "They need to find their name on the list. It takes **1 minute** if the list is long. If many come at the same time—around **20 people**—they need to queue like **10 minutes**. We need to reduce the queue, if possible **less than 20 seconds**."
- Quantified adjectives: *"many"* = **~20 people arriving together**; *"long queue"* = **10 minutes**; target check-in speed = **< 20 seconds per student** (Lab-02 `QAS-02` tightens this further to `<= 1.0 s` for 95 % of scans).

### Q9 (Sron Lyfang) — Organiser devices and hall Wi-Fi drops (Quality: Offline)
- Client: "We have mobile phones and tablets to read comments on social media to see who registered, and we have a backup plan of a participant list so when there is no Wi-Fi we use that one."

### Q10 (Sron Lyfang) — Event reminders and usability without training (Quality: Usability)
- Client: "Contact students using registration info to inform one by one, and also create a Telegram group for the event. On mobile phone so it is simple: registration and log in only one time and able to use it without logging in again. Simple for club members to see the list of participants, text size should be big enough to read clearly, and not too much info so they can read quickly."

### Q11 (Bou Socheat) — Student personal data needed (Personal Data)
- Client: "Student ID and phone number. Need school email—one of the two."
- Conflict noted (`C1`): Making phone number mandatory conflicts with `lab03/data-inventory.md` (phone is optional opt-in only). Because the client accepted *"one of the two"* (school email or phone), using mandatory **student ID + school email** with **optional opt-in phone** satisfies both sides.

## Wrap-up

### Q12 (Whole team) — What we should have asked
- Client: "How we delay an event—we need to delay because something happened in the middle, and how we can notify participants. Maybe cancel or delay, and how long before should we notify. Organisers or leaders want to change the date of an event or cancel; they should be able to."
- New requirement surfaced: Club leaders/organisers need to **reschedule (delay) or cancel** a published event and notify all registered participants (`FR-16a`, `FR-16b`).

## Top 3 needs confirmed at wrap-up
1. Replace manual social-media comment sign-ups with one system that enforces room capacity, tracks cancellations, and generates attendance reports without taking 2–3 days.
2. Cut door verification from 1 minute per guest to well under 20 seconds (`<= 1.0 s` target) on phones/tablets with an offline backup list when Wi-Fi drops.
3. Let club leaders reschedule or cancel an event mid-way and notify registered students automatically, using a simple one-time login and readable mobile layout.

## Open questions
*(Sent to the client via team channel / GitHub issue labelled `question` on 2026-12-16.)*

1. **Question (from Q12):** When a club leader delays or cancels an event, how many hours in advance should participants be notified?
   - **Status / Answer:** Pending client confirmation (proposed default: immediate notification upon status/date change, and at least 2 hours before start when planned).
2. **Question (from Q11 / C1):** Since school email is available for every ITC student, can phone numbers remain strictly optional (opt-in for SMS reminders)?
   - **Client answer (2026-12-14, C1):** Yes—school email handles confirmations/reminders; phone stays optional and hidden from organiser screens.
3. **Question (from Q3 / C2):** Should student cancellations close 24 hours before start?
   - **Client answer (2026-12-14, C2):** Yes—keep 24 hours (`start - now >= 24 h`) as the cancellation cutoff.