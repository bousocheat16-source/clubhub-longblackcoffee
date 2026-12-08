# Lab-04 · Record of what changed

Team: **longblackcoffee** · Date: **2026-12-08**

## Lab-04 files

| File | Task | Description |
|------|------|-------------|
| `lab04/fundamental-activities.md` | 1 | Maps specification, design/implementation, validation, and evolution to Club Hub roles, weeks, artifacts, ISO 12207 processes, and semester loops. |
| `lab04/scores/bousocheat16-source.md` | 2 | Individual process comparison scores for Waterfall, Incremental, and Scrum-style models. |
| `lab04/scores/Choulita.md` | 2 | Individual process comparison scores for Waterfall, Incremental, and Scrum-style models. |
| `lab04/scores/lyfang519.md` | 2 | Individual process comparison scores for Waterfall, Incremental, and Scrum-style models. |
| `lab04/scores/Sereyboth-cmd.md` | 2 | Individual process comparison scores for Waterfall, Incremental, and Scrum-style models. |
| `lab04/scores/Vathanabe.md` | 2 | Individual process comparison scores for Waterfall, Incremental, and Scrum-style models. |
| `lab04/process-comparison.md` | 2 | Team weighted comparison matrix, full score calculation, sensitivity check, and process conclusion. |
| `lab04/process-decision.md` | 3 | PDR-001 process decision record (context, options, hybrid decision, tailoring table, consequences, and approvals). |
| `lab04/process.mmd` | 3 | Mermaid flowchart of the chosen hybrid process from week 5 to week 14 with roles and sprint feedback loop. |
| `lab04/iteration-plan.md` | 4 | Mermaid Gantt chart, iteration goals, and sprint capacity plan for weeks 5 to 14. |
| `lab04/reuse-inventory.md` | 5 | Make-or-reuse analysis of eight Club Hub core needs, licence compatibility check, and CTest verification. |
| `CMakeLists.txt` | 5 | Updated with pinned `FetchContent` declarations for GoogleTest (`v1.17.0`) and `rapidcsv` (`v9.09`), plus `csv_smoke_test`. |
| `tests/data/events.csv` | 5 | Sample two-event CSV fixture used by the `rapidcsv` smoke test. |
| `tests/csv_smoke_test.cpp` | 5 | GoogleTest smoke test proving `rapidcsv` builds, links, and parses event titles and capacities. |
| `licenses/rapidcsv-LICENSE.txt` | 5 | BSD-3-Clause licence text for `rapidcsv` referenced in `THIRD_PARTY_NOTICES.md`. |
| `lab04/v-model-trace.md` | Challenge | V-model traceability mapping from Club Hub `REQ-12` down to unit tests and Gherkin acceptance scenarios. |
| `include/clubhub/CancellationPolicy.hpp` | Challenge | Header defining the 24-hour cancellation rule verified at the unit level. |
| `tests/cancellation_rule_test.cpp` | Challenge | GoogleTest unit tests verifying the cancellation policy boundary cases. |
| `lab04/cmmi-reflection.md` | Challenge | Team CMMI maturity reflection and concrete process improvement action. |
| `lab04/README.md` | 5 | Summary of Lab-04 deliverables, reused inputs, added dependencies, and change log. |

## Inputs reused

| Input | File | Version / commit |
|-------|------|------------------|
| Team charter | `lab01/team-charter.md` | af0b599 |
| Problem statement | `lab01/problem-statement.md` | c35c08a |
| Application type | `lab02/adr-001-application-type.md` | 0f35f89 |
| Repository licence | `LICENSE` | 56bffbb |

## Dependencies added

| Library | Version (pinned) | Licence | Purpose |
|---------|------------------|---------|---------|
| GoogleTest (`google/googletest`) | `v1.17.0` | BSD-3-Clause | Unit testing framework integrated with CTest (`clubhub_tests`, `csv_smoke_test`). |
| rapidcsv (`d99kris/rapidcsv`) | `v9.09` | BSD-3-Clause | Header-only CSV parser for loading event and registration data. |

## Change log

| Date | Change | Author |
|------|--------|--------|
| 2026-12-08 | Lab-04: fundamental activities, scored process comparison, PDR-001 & diagram, iteration plan, reuse inventory, FetchContent (`googletest v1.17.0`, `rapidcsv v9.09`), smoke test, V-model trace, and CMMI reflection | Product Owner (Team longblackcoffee) |