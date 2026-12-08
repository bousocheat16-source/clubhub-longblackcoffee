# Process comparison · Team longblackcoffee · v1.0

Scale: 1 = fits Club Hub badly on this criterion, 5 = fits very well.

| Criterion               | Weight | Waterfall | Incremental | Scrum-style | Justification (one line each) |
|-------------------------|-------:|----------:|------------:|------------:|-------------------------------|
| Requirements stability  |     20 |         2 |           4 |           4 | Core features are defined, while UI/UX, offline sync, and recommendation rules evolve iteratively with feedback. |
| Client availability     |     15 |         2 |           4 |           4 | Weekly 30-minute TA lab reviews support regular sprint or increment demos rather than one upfront sign-off. |
| Team experience         |     15 |         3 |           4 |           3 | Our Year 2 team knows sequential coding well, but formal Scrum ceremonies and CMake/testing take practice. |
| Deadline (week 14)      |     25 |         2 |           4 |           5 | Time-boxed sprints guarantee a demo-ready core before Week 14 instead of risking late big-bang integration. |
| Risk                    |     25 |         2 |           4 |           4 | Early iterations catch offline check-in sync, CSV handling, and multi-developer integration bugs before finals. |
| **Weighted score**      |    100 |      2.15 |        4.00 |        4.10 |                               |

## Why these weights
- Requirements stability (20): Core Club Hub roles and event check-ins are fixed in the brief, but details like waiting lists, offline conflict handling, and UI layout still evolve during implementation.
- Client availability (15): Our TA provides roughly 30 minutes of weekly lab feedback, making stakeholder availability moderate rather than daily or one-time only.
- Team experience (15): Our five-member Year 2 team has strong foundational programming skills in C++20 and web technologies, but limited experience with strict industry Scrum ceremonies and build/test tooling.
- Deadline (week 14) (25): Week 14 is a strict, non-negotiable academic submission and demo deadline, making predictable milestone delivery essential.
- Risk (25): Technical risks—specifically offline check-in synchronization, CSV edge cases, and integrating code across five teammates—must be validated early so they do not block the final demo.

## Calculation for one model
Calculation, Scrum-style:
(20×4 + 15×4 + 15×3 + 25×5 + 25×4) / 100 = (80 + 60 + 45 + 125 + 100) / 100 = 410 / 100 = 4.10

## Sensitivity check
Moving 10 points from Risk (25 → 15) to Team experience (15 → 25) updates the weighted scores to Waterfall = 2.25, Incremental = 4.00, and Scrum-style = 4.00, tying Scrum-style and Incremental for first place instead of leaving Scrum-style as the sole winner.

## Conclusion
Scrum-style iterative development scores highest (4.10) because its time-boxed sprints best protect our hard Week 14 deadline while letting us adapt to weekly TA feedback and test risky features early. Its primary weakness for Team `longblackcoffee` is our limited experience with formal Scrum ceremonies and the overhead of running strict sprints alongside other university courses. A lightweight hybrid combining Scrum's short 1–2 week time-boxed sprints with Incremental Delivery's milestone-based module releases would score even better by preserving iterative feedback without heavy ceremony overhead.