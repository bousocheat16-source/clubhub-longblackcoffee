# PDR-001 · Development process for ITC Club Hub
Status: Accepted
Date: 2026-12-04        Deciders: Be Sovanntheavathana, Bou Socheat, Leng Choulita, Sron Lyfang, Sarim Sereyboth

## Context
1. Team longblackcoffee consists of 5 students working roughly 6 hours per person per week over a 15-week semester (source: `lab01/team-charter.md` fallback).
2. The teaching assistant acts as the client and is available weekly for roughly 30 minutes to clarify requirements and review increments (source: case-study brief).
3. The course enforces fixed milestones: a midterm checkpoint reviewing requirements and UML models in week 8, two development sprints in weeks 9–12, and final submission and demo in week 14 (source: case-study brief).
4. Requirements are still evolving in week 4—core rules are known, but details such as the waiting list, reminder format, and reporting layout remain uncertain (source: `lab01/problem-statement.md`).
5. The team has basic-to-intermediate C++20 and Git experience, is new to CMake with GoogleTest, and has limited prior experience running formal Scrum sprints (source: `lab01/team-charter.md`).

## Options considered
| Option                       | Weighted score (Task 2) | Pro | Con |
|------------------------------|------------------------:|-----|-----|
| A. Waterfall                 | 2.15                    | Simple milestone tracking and fits graded upfront documents. | Client sees working software only in week 13; late changes are costly. |
| B. Incremental delivery      | 4.00                    | Delivers working slices early and lowers integration risk. | Assumes requirements per slice are mostly stable before coding begins. |
| C. Scrum-style iterative     | 4.10                    | Absorbs changing requirements through short sprints and weekly client feedback. | Pure Scrum omits upfront SRS/UML milestones and a dedicated hardening week. |
| D. No defined process        | n/a                     | Zero planning or ceremony overhead at the start. | High risk of unreviewed code, missed rules, last-minute integration failure, and uneven team workload. |

## Decision
We will use a **Hybrid process: Scrum-style iterative development inside fixed course milestones** (tailored from Option C, the Task 2 winner) because it satisfies graded upfront deliverables (SRS and UML in weeks 5–8) while using two-week sprints (weeks 9–12) to gather early TA feedback and absorb requirement changes safely.

| Element | Reference practice (Scrum) | Our tailoring | Reason |
|---------|----------------------------|---------------|--------|
| Up-front work | Emergent architecture and minimal upfront documents. | Dedicated specification and UML modelling in weeks 5–7, plus Checkpoint 1 in week 8. | The course grades the SRS, UML models, and walking skeleton at the midterm checkpoint. |
| Iteration length | Sprints of 1 month or less. | Two 2-week sprints: Sprint 1 (weeks 9–10) and Sprint 2 (weeks 11–12). | Fits the 4-week build window while giving two full client feedback cycles. |
| Meetings (Daily Scrum) | 15-minute daily stand-up. | Mon / Wed / Fri 10-minute sync in team chat. | Part-time students with conflicting class schedules cannot meet every day. |
| Roles | Dedicated Product Owner, Scrum Master, and Developers. | One fixed Product Owner; Scrum Master rotates each sprint; all 5 members write code and tests. | A 5-student team cannot afford full-time non-coding roles; rotating Scrum Master spreads process ownership. |
| Documents | Only lightweight, immediately useful artifacts. | Maintain graded `lab05/srs.md`, `lab06/` UML models, `lab04/process-decision.md`, and `CHANGELOG.md`. | Required for course assessment and keeps design decisions visible across the team. |
| Definition of Done | Team-defined quality bar per increment. | Code builds with zero warnings, all GoogleTest cases pass in CI, PR approved by 1 teammate, and story demoed to TA. | Prevents unreviewed merges and ensures working software at every sprint review. |
| Hardening | Not a separate phase in Scrum. | Week 13 dedicated to bug fixes, regression testing, and feature freeze before week 14 demo. | Protects the final graded submission from last-minute regressions. |

## Consequences
Positive:
- Early working software at the end of Sprint 1 (week 10) surfaces misunderstood rules while there is still time to adapt in Sprint 2.
- Fixed milestones keep graded SRS, UML, and midterm deliverables on schedule.
- Explicit Definition of Done and PR reviews prevent "hero coding" and keep code quality consistent across all 5 members.

Negative / risks (with mitigation):
- **Risk: Upfront weeks 5–8 slip and shrink Sprint 1.** *Mitigation:* Time-box SRS and UML drafts strictly; move non-essential details (Should/Could features) to the backlog for Sprint 1 refinement.
- **Risk: Rotating the Scrum Master causes missed reviews or board drift.** *Mitigation:* Use a short handover checklist at the end of Sprint 1 and enforce GitHub branch protection requiring 1 PR approval.
- **Risk: Overcommitting sprint capacity during exam weeks.** *Mitigation:* Plan against realistic net capacity (~48 h per sprint after reserving 20% for ceremonies, roughly 10–12 small stories) and cut Could-have scope first if behind.

## Process diagram (source: `lab04/process.mmd`)
```mermaid
flowchart TD
  R["Requirements & SRS (week 5–6) · Product Owner & Business Analyst"] --> M["UML Modelling & Walking Skeleton (week 7) · Developers"]
  M --> C1["Checkpoint 1 Review (week 8) · Whole team & Client"]
  C1 --> PB["Product Backlog · Product Owner"]
  PB --> SP["Sprint Planning · Whole team"]
  SP --> DT["Develop & Test · Developers & Testers"]
  DT --> SR["Sprint Review · Client & Product Owner"]
  SR -. "new or changed stories" .-> PB
  SR --> RET["Retrospective · Whole team"]
  RET --> DEC{"Another sprint? · Product Owner & Scrum Master"}
  DEC -- "yes" --> SP
  DEC -- "no" --> H["Hardening & Freeze (week 13) · Developers & DevOps"]
  H --> SUB["Submission & Final Demo (week 14) · Whole team & Client"]
```

## Approvals
- Bou Socheat, 2026-12-04: accepted
- Be Sovanntheavathana, 2026-12-04: accepted
- Leng Choulita, 2026-12-04: accepted
- Sron Lyfang, 2026-12-04: accepted
- Sarim Sereyboth, 2026-12-04: accepted