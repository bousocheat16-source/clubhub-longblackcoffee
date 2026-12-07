# CMMI reflection · Team <clubhub-longblackcoffee>

## Where we are today (level 1 — Initial) and the evidence

Today our team operates at **CMMI Maturity Level 1 (Initial)**. Our work is driven by individual effort and ad-hoc coordination rather than an organization-wide or team-standardized set of managed processes. In `lab01/team-charter.md` and `lab01/problem-statement.md`, we established basic group norms, roles, and problem context, and in `lab02/application-type.md` we defined our core technical direction and quality attributes. However, we do not yet have tracked quantitative baselines for estimation accuracy, formal defect review checklists across all pull requests, or verified sprint velocity metrics from completed development sprints. Progress depends heavily on individual initiative and informal check-ins, which is typical at Level 1 when a project is still moving from planning into active implementation.

## The practice area we adopt now and why

The CMMI practice area we will adopt starting in Sprint 1 is **Peer Reviews** (within Engineering & Quality / Verification practices). Because ITC Club Hub has strict domain and business rules—such as preventing overbooking capacity, blocking duplicate student registrations, enforcing the 24-hour cancellation cutoff, rejecting past events, and restricting event publishing to approved clubs—a subtle logic bug or off-by-one time comparison can easily slip past a single author. Lightweight, structured peer reviews catch edge cases, requirement misunderstandings, and C++20/CMake pitfalls early before code merges into the main branch, while also sharing knowledge across developers who have varying familiarity with C++, GoogleTest, and the codebase.

## Three actions (who, from when)

1. **Mandatory PR checklist and reviewer assignment (All Developers and Product Owner, starting Week 9 / Sprint 1):** Every pull request touching `include/`, `src/`, or `tests/` must be reviewed by at least one teammate not authoring the change before merge, checking business-rule alignment, edge/boundary cases, and build/test cleanliness.
2. **Time-boxed review slots in the sprint rhythm (Scrum Master for Sprint 1, starting Week 9):** Reserve short, scheduled peer-review blocks after mid-sprint milestones so pull requests do not pile up at the end of Sprint 1 or Sprint 2.
3. **Defect and finding logging during reviews (Rotating code/test reviewers, starting Week 9):** Record major issues caught during review (such as boundary errors, missing tests, or rule mismatches) in the PR discussion or review notes so recurring mistakes become visible.

## How we measure it (metric, target) and when we check

- **Metric:** Percentage of pull requests merged during Sprint 1 that have at least one documented peer review completed prior to merge (alongside the count of logic/boundary defects caught before testing/demo).
- **Target:** **100%** of Sprint 1 pull requests reviewed prior to merge, with at least **1** concrete logic or edge-case issue identified and resolved via peer review before merge.
- **Review checkpoint:** We will evaluate this metric together at the **Sprint 1 retrospective** (end of Week 10) and decide whether to tighten our review checklist for Sprint 2.
