# SRS review checklist · ITC Club Hub
Version 1.0 · 2026-12-14 · Team longblackcoffee

| # | Check | Yes/No | Findings |
|---|-------|--------|----------|
| 1 | Every requirement has a unique id and a source | Yes | All 18 functional requirements (`FR-01`–`FR-13b`) cite their raw need (`N-xx`) and user requirement (`UR-xx`), and all 13 non-functional requirements (`NFR-01`–`NFR-13`) cite `Lab-02 QAS-01`–`QAS-06` or `Lab-03` inventory fields. |
| 2 | Unambiguous: no weak words (fast, easy, user-friendly, etc.) | Yes | Replaced vague adjectives with exact thresholds (`<= 1.0 s`, `>= 20` check-ins/min, `<= 5` taps, `<= 60 s`, `start - now >= 24h`, `< 5 minutes`, `>= 99.5 %`). |
| 3 | Singular: one "shall" per requirement | Yes | Compound requirements were split into singular statements (`FR-02a`/`FR-02b`, `FR-08a`/`FR-08b`, `FR-09a`/`FR-09b`, `FR-11a`/`FR-11b`, `FR-13a`/`FR-13b`), each with one "shall". |
| 4 | Testable: a test or inspection can pass or fail | Yes | Every FR and NFR has an objective pass/fail verification method and target GoogleTest (`Class_Behaviour`) or CI/inspection check in Section 4. |
| 5 | Complete: errors and boundaries (full, past, 24 h) covered | Yes | Covers full capacity (`FR-06`), duplicate booking (`FR-07`), past start time (`FR-05`), exact 24-hour boundary (`FR-08a`: `24 h` accepted, `24 h - 1 s` rejected), and duplicate check-in (`FR-09b`). |
| 6 | Consistent: no two requirements contradict | Yes | All three stakeholder conflicts (`C1` optional phone, `C2` 24-hour cancellation, `C3` club-level approval) are resolved consistently across `FR-01`–`FR-13b` and `NFR-10`. |
| 7 | Feasible: buildable in C++20 with a CLI in two sprints | Yes | Must stories total 30 SP (`55.6 %` of 54 SP, below the 60 % cap) and fit within the 96 net development hours across Sprint 1 and Sprint 2 (`lab04/iteration-plan.md`). |
| 8 | Every NFR has a measure and a load or condition | Yes | Every NFR specifies both a numeric measure and its operating condition (e.g., `NFR-02`: `>= 95 %` within `<= 1.0 s` under `200` arrivals in `10 min` over `1 Mbps` Wi-Fi). |
| 9 | Each personal data field has visibility and retention | Yes | `NFR-07`–`NFR-13` define exact role visibility and deletion triggers for all 7 retained fields (`studentId`, `name`, `email`, `phone`, `clubMemberships`, `attendance`, `facultyAndYear`). |
| 10 | Scope lists what is out of scope | Yes | Section 1.2 explicitly excludes ticket payments, room booking, real-time group chat, and live ITC student database integration. |S