# GitHub Projects — Recommended Portfolio Workflow

Use one GitHub Project board as the portfolio-wide engineering backlog. Keep source code in repositories; use the Project board to plan and track work.

## Board

Suggested name: **Engineering Portfolio — Roadmap**

Suggested views:
1. **Board** — grouped by Status for day-to-day work.
2. **Table** — all issues with priority, project, status, and target date.
3. **Roadmap** — grouped by project or milestone for larger releases.

## Status field

Use these values:
- Backlog
- Ready
- In progress
- In review
- Testing
- Blocked
- Done

## Recommended fields

| Field | Type | Values / purpose |
|---|---|---|
| Status | Single select | Workflow stage |
| Priority | Single select | P0, P1, P2, P3 |
| Project | Single select | ULTRON, Railway Reservation, Desert Rider, Munich Map, Arduino |
| Area | Single select | Python, C/C++, UI, Embedded, Security, Documentation, Testing |
| Target date | Date | Optional planned completion |
| Estimate | Number | Optional effort estimate |

## Labels

Use consistent issue labels: bug, enhancement, documentation, testing, security, good first issue, blocked, hardware, python, embedded.

## How to use the board

1. Create an issue for each concrete bug, feature, refactor, or documentation task.
2. Add the issue to the portfolio Project and set Project, Area, Priority, and Status.
3. Move work to **In progress** only when it is actively being developed.
4. Move it to **In review** when the code and documentation are ready for review.
5. Move it to **Testing** while automated or manual verification is underway.
6. Move it to **Done** only after the acceptance criteria are met.
7. Keep blocked work visible and record the reason in the issue.

## Suggested ULTRON milestones

1. Provenance and license clearance
2. Secret and certificate cleanup
3. Remote-dashboard security redesign
4. Safe tool permissions and developer-agent isolation
5. Modular architecture and configuration
6. Dependency lock and reproducible setup
7. Automated tests and CI
8. Windows integration verification
9. Documentation and first public release

## Acceptance rule

A task is not complete merely because code was changed. Record the test evidence and state what remains unverified. For hardware work, distinguish source review, simulation, bench testing, and full-system testing.
