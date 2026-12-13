# Lab-05 · Requirement Engineering
Version 1.0 · 2026-12-13 · Team SteavInMotion

## Files
| File | Content |
|------|---------|
| interview-script.md | Script for the client interview |
| interview-notes.md | Client's answers and open questions |
| raw-needs.csv | Needs extracted from the interview and brief |
| requirements.md | User and system requirements |
| conflicts.md | Decisions on conflicts C1 to C3 |
| user-stories.md | User stories, scenarios and INVEST check |
| use-case-register.md | UC-02 Register for an event |
| srs.md | Software requirements specification |
| srs-review.md | Our review of the partner team's SRS |
| backlog.csv | Prioritised and estimated stories |
| traceability.csv | Requirements traced to stories and tests |
| README.md | Summary of Lab-05 |

## Inputs reused
| Input | File | Version, tag or commit |
|-------|------|------------------------|
| Problem and stakeholders | lab01/ | 0493f32 |
| Quality scenarios | lab02/ | e878a69 |
| Data inventory | lab03/ | adc77ad |
| Iteration plan | lab04/ | 5cbb594 |

## Backlog
Must share: 36 SP / 60 SP = 60 % (limit 60 %)

## Value vs effort
```mermaid
quadrantChart
  title Must and Should stories: value vs effort
  x-axis Low effort --> High effort
  y-axis Low value --> High value
  quadrant-1 Plan carefully
  quadrant-2 Do first
  quadrant-3 Fill in later
  quadrant-4 Defer
  US-03 06 12: [1, 1]
  US-05 09: [0.6, 1]
  US-01 04 10 13: [0.6, 0.8]
  US-02 07 14: [0.4, 0.8]
  US-08 17: [0.4, 0.6]
    US-11 16: [1, 0.6]
```

## Traceability gaps
- FR-20: the cancellation violation rule is not yet defined.
- FR-21, NFR-07: the administrator field list is not yet defined.
- NFR-04, NFR-06, NFR-08: no user story covers these privacy requirements yet.

## Change log
| Date | Version | What changed | Who |
|------|---------|--------------|-----|
| 2026-12-13 | 1.0 | Added backlog, traceability, issues and README | Phorst Chan Sereywattana |