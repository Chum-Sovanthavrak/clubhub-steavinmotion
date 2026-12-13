# SRS review checklist (copy into srs-review.md)

| # | Check | Yes/No | Findings |
|---|---|---|---|
| 1 | Every requirement has a unique id and a source | Yes | `FR-01`–`FR-25` and `NFR-01`–`NFR-21` have IDs and sources, though `DC-01`–`DC-08` are in a table without individual IDs/sources and `FR-19` has a mismatched source ID. |
| 2 | Unambiguous: no weak words (fast, easy, user-friendly, etc.) | Yes | No obvious weak words like "fast", "easy", or "user-friendly" appear in the requirements, though several items still lack exact thresholds or boundaries. |
| 3 | Singular: one "shall" per requirement | Yes | Each numbered `FR-*` and `NFR-*` item uses a single `shall` statement. |
| 4 | Testable: a test or inspection can pass or fail | Partial | Most requirements list a verification method, but some grouped rows in Section 4 and edge cases lack clear pass/fail conditions. |
| 5 | Complete: errors and boundaries (full, past, 24 h) covered | No | `FR-17` lacks a cancellation cutoff window, and registration, QR check-in, and offline sync (`FR-14`–`FR-22`) miss duplicate, past-event, invalid/duplicate QR, and sync-conflict rules. |
| 6 | Consistent: no two requirements contradict | No | Mandatory phone collection (`FR-14`, `FR-15`, `NFR-08`) conflicts with open confirmation notes in Section 5.1, and role/media/source details have mismatches. |
| 7 | Feasible: buildable in C++20 with a CLI in two sprints | No | Specifies a web-based PWA frontend, REST APIs, and an undecided C++ HTTP server framework (`DC-08`) rather than a C++20 CLI buildable in two sprints. |
| 8 | Every NFR has a measure and a load or condition | Partial | Several `NFR-*` items define concrete metrics and conditions, while items like `NFR-20` ("minor feature update") lack clear scope bounds. |
| 9 | Each personal data field has visibility and retention | Partial | Section 3.6 covers retention, masking, logs, and backups for many fields, but emergency full-phone lookup roles and exact field-level permissions remain open in Section 5.1. |
| 10 | Scope lists what is out of scope | Yes | Section 1.2 includes an explicit out-of-scope list, though `FR-03` ("past event photos") and open items in Section 5.1 create friction with it. |

## Detailed Findings

| ID | Location | Characteristic Violated | Finding | Suggestion | Severity |
|---|---|---|---|---|---|
| F-01 | Version history (`1.0`), Section 1.3, Section 3.9 (`DC-08`), Section 5.1 | Complete / Unambiguous | Version `1.0` baseline date is `TBD` and `DC-08` leaves the C++ HTTP server framework undecided. | Set the `1.0` baseline date upon peer-review completion and lock in the implementation/framework approach. | Major |
| F-02 | Section 3.2 (`FR-17`, `FR-18`) | Complete / Unambiguous | `FR-17` allows cancellation before event start without a cutoff window or late-cancellation/no-show handling. | Specify the exact cancellation cutoff rule and how late cancellations or no-shows are handled. | Major |
| F-03 | Section 3.2 (`FR-14`–`FR-18`, `FR-20`–`FR-22`) | Complete / Testable | Registration, QR check-in, and offline sync omit handling for duplicate registrations, past events, invalid/duplicate QR scans, and sync conflicts. | Add explicit rejection and conflict-resolution rules for duplicate registrations, expired events, invalid/duplicate QR codes, and sync collisions. | Major |
| F-04 | Section 3.2 (`FR-14`, `FR-15`), Section 3.6 (`NFR-08`–`NFR-11`), Section 5.1 | Consistent | Mandatory phone rules conflict with open confirmation items in Section 5.1 regarding Lab 03's optional wording and emergency full-phone lookup roles. | Reconcile mandatory phone collection with Lab 03 and define exact role permissions for masked vs. unmasked phone access. | Major |
| F-05 | Section 1.3, Section 3.2 (`FR-03`–`FR-25`), Section 3.6 (`NFR-12`) | Consistent / Unambiguous | Role terms `Club President`, `Club Organiser`, and `leaders` are used inconsistently without clear permission boundaries. | Standardize role names across all sections and explicitly state which role can approve memberships, create events, view rosters, and export reports. | Minor |
| F-06 | Section 2 (`References` #5), Section 3.2 (`FR-19`) | Consistent | Section 2 cites `FR-01 to FR-14` while Section 3.2 runs to `FR-25`, and `FR-19` (event reminders) maps to announcement source `FR-04 / UR-04`. | Update Section 2's requirement ID range to match the document and correct `FR-19`'s source reference. | Minor |
| F-07 | Section 1.3, Section 3.1.1–3.1.2, Section 3.9 (`DC-01`–`DC-08`) | Feasible | Design specifies a web/PWA frontend and an undecided C++ HTTP server framework rather than a C++20 CLI application suitable for two sprints. | Align the architecture and design constraints (`DC-*`) with the project's C++20 CLI scope and two-sprint feasibility. | Major |
| F-08 | Section 3.2 (`FR-03`, `FR-24`), Section 3.7 (`NFR-20`), Section 4 | Testable / Complete | `FR-03` mentions past-event photos despite privacy/scope rules, `FR-24` omits report fields, `NFR-20` lacks update-size bounds, and Section 4 groups multiple IDs into single rows. | Clarify `FR-03` media rules, list `FR-24` report fields, define `NFR-20` scope, and split/specify pass/fail checks in Section 4. | Minor |

## Conclusion

Team CodeHater's SRS draft has a solid overall structure and already covers several privacy and data-retention rules in detail. However, before freezing version `1.0`, the team should align the architecture and design constraints with a feasible two-sprint C++20 CLI plan, add explicit edge-case and boundary handling for registration, cancellation, QR check-in, and offline sync, and resolve open contradictions around mandatory phone numbers, role permissions, and requirement references.