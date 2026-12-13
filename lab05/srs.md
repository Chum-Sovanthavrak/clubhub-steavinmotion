# ITC Club Hub · Software Requirements Specification
Structure adapted from ISO/IEC/IEEE 29148:2018

| Version | Date | Author | Change |
|---------|------|--------|--------|
| 0.1 | 2026-12-13 | Team SteavInMotion | Initial draft from requirements.md, conflicts.md, user-stories.md, and use-case-register.md |
| 1.0 | 2026-12-14 | Team SteavInMotion | Baseline after peer review (resolved REV-01 through REV-10) |

## 1. Introduction

### 1.1 Purpose
This Software Requirements Specification (SRS) defines the functional requirements, non-functional quality requirements, external interfaces, data/privacy controls, and verification criteria for **ITC Club Hub** (Release 1). It is intended for the **SteavInMotion** development team, the Product Owner, the client (**Pin Seavmuy**), the teaching assistant, and partner peer-review teams.

### 1.2 Scope
- **In Scope (Release 1):**
  - Club registration (`Pending` status) and administrator approval or rejection.
  - Event creation by approved clubs and individual administrator approval prior to student visibility (`C3`).
  - Browsing published events across clubs, student event registration with unique ticket IDs (`TKT-<EVENT_ID>-<SEQ>`), and duplicate, past-event, and capacity checks.
  - Student cancellation up to 24 hours before event start (`C2`), freeing one seat, violation tracking for late cancellations/no-shows, and atomic door check-in via ticket ID.
  - FIFO waiting-list queueing for full events with automatic promotion when a seat opens.
  - Pre-event reminders sent 24 hours prior to event start to active registrants.
  - Role-aware access to registration/attendance records, monthly activity reporting, and persistent storage via a cross-platform C++20 CLI and CSV/JSON files.
- **Out of Scope (Release 1):**
  - Graphical web or mobile frontends (Release 1 operates exclusively through a C++20 CLI across Linux, macOS, and Windows terminals).
  - Online ticket payments, fees, or financial transactions.
  - Real-time in-app chat or messaging between students and organisers.
  - Direct integration with external university room-booking or registrar ERP systems.

### 1.3 Product Overview
- **Users:** Student, Club Leader, Event Organiser, and Administrator.
- **Main Functions:** Manage club approval and individual event approval; publish events; register, waitlist, cancel, and check in students; send event reminders; track event attendance and policy violations; and generate monthly club activity reports.
- **Limitations & Context:** Built as a cross-platform C++20 command-line application (Linux, macOS, Windows) with CSV/JSON persistence over a two-sprint schedule; must tolerate save interruptions while protecting personal data according to role and retention policies.

### 1.4 Definitions
1. **Club:** A student organisation registered in ITC Club Hub.
2. **Event:** A scheduled club activity with title, date, start time, location, capacity, and description.
3. **Registration:** A record linking a student and an event with its current status (`Registered`, `Cancelled`, `CheckedIn`, or `Waitlisted`).
4. **Ticket ID:** A unique identifier (`TKT-<EVENT_ID>-<SEQ>`) issued upon successful registration and used by an organiser during event check-in.
5. **Check-in:** Verifying an active registration for an event and atomically recording arrival at the door against event capacity.
6. **Waiting List:** A first-in, first-out (FIFO) queue of students who request entry when an event has reached its capacity limit.
7. **Organiser:** A person authorised to manage an event's registration list and check in attendees at the door.
8. **24-Hour Cancellation Cutoff:** The deadline 24 hours before event start time governing standard student cancellations (`C2`).
9. **Cancellation Policy Violation:** A recorded infraction triggered when a registered student cancels within 24 hours of event start (if forced by an administrator) or fails to check in (no-show).

## 2. References
1. **ISO/IEC/IEEE 29148:2018** — Systems and software engineering — Life cycle processes — Requirements engineering.
2. **ISO/IEC 25010** — Systems and software quality requirements and evaluation (SQuaRE) quality categories.
3. **`lab02/quality-scenarios.md`** — Quality attribute scenarios (`QAS-01` to `QAS-06`).
4. **`lab03/data-inventory.md`** — Personal data inventory, field retention/access rules, copy policies, and phone lifecycle (updated to align with `C1` mandatory registration phone rule).
5. **`lab05/requirements.md`** — Classified user requirements (`UR-01` to `UR-21`), functional requirements (`FR-01` to `FR-26`), and non-functional requirements (`NFR-01` to `NFR-09`).
6. **`lab05/conflicts.md`** — Resolved conflicts `C1`, `C2`, and `C3` agreed with client Pin Seavmuy (`2026-12-04`).
7. **`lab05/user-stories.md` & `lab05/use-case-register.md`** — User stories (`US-01` to `US-12`) and use case `UC-02`.

## 3. Specific Requirements

### 3.1 External Interfaces
- **Command-Line Interface (CLI):** Cross-platform terminal interface (Linux, macOS, Windows) accepting structured commands and flags for club/event management, registration, waiting-list operations, cancellation, check-in, reminders, and reporting, returning deterministic status or error codes and messages.
- **File Storage Interface:** Reads and writes persistent records in UTF-8 CSV or JSON files (such as `data/students.csv`, `data/clubs.csv`, `data/events.csv`, and `data/registrations.csv`) using atomic write-and-rename persistence.

### 3.2 Functions
- **FR-01:** The system shall display published events from all clubs in one list.  
  Priority: Must · Source: UR-01, N-01, US-05 · Verification: test
- **FR-02:** The system shall allow a club leader to create an event with a title, date, start time, location, capacity, and description.  
  Priority: Must · Source: UR-15, N-15, US-03 · Verification: test
- **FR-03:** The system shall allow a club leader to set the attendance limit (positive integer >= 1) for each of their club's events.  
  Priority: Must · Source: UR-12, N-12, US-03 · Verification: test
- **FR-04:** The system shall record a newly submitted club with the status `Pending` and reject duplicate club names (case-insensitive).  
  Priority: Must · Source: UR-16, N-16, US-01 · Verification: test
- **FR-05:** The system shall allow an administrator to approve or reject a `Pending` club.  
  Priority: Must · Source: UR-17, N-17, US-02 · Verification: test
- **FR-06:** The system shall block event publication if the club is not approved.  
  Priority: Must · Source: UR-15, UR-17, C3, US-03 · Verification: test
- **FR-07:** The system shall allow an administrator to approve or reject an individual event before publication.  
  Priority: Must · Source: UR-15, C3, US-04 · Verification: test
- **FR-08:** The system shall block event publication until an administrator has approved that event.  
  Priority: Must · Source: UR-15, C3, US-04, US-05 · Verification: test
- **FR-09:** The system shall create a registration with the status `Registered` when an eligible student successfully registers for a published event.  
  Priority: Must · Source: UR-02, N-02, UC-02, US-06 · Verification: test
- **FR-10:** The system shall reject registration if the student profile does not contain a valid non-empty phone number (`C1`).  
  Priority: Must · Source: UR-11, N-11, C1, US-06 · Verification: test
- **FR-11:** The system shall reject a second active (`Registered` or `Waitlisted`) registration for the same student and event.  
  Priority: Must · Source: UR-02, UC-02, US-07 · Verification: test
- **FR-12:** The system shall reject registration for an event whose start time has passed.  
  Priority: Must · Source: UR-02, UC-02, US-08 · Verification: test
- **FR-13:** The system shall atomically validate remaining seats and reject any direct registration that would exceed the event capacity, including simultaneous requests for the last place.  
  Priority: Must · Source: UR-02, UR-12, N-13, UC-02, US-09 · Verification: test
- **FR-14:** The system shall issue a unique ticket ID formatted as `TKT-<EVENT_ID>-<6_DIGIT_SEQ>` (monotonically incremented per event and verified unique across all stored registrations) for each `Registered` entry.  
  Priority: Must · Source: UR-04, N-04, US-06 · Verification: test
- **FR-15:** The system shall allow the event organiser to check in a registered student using a valid ticket ID for that event (`Registered` -> `CheckedIn`) and reject invalid, cancelled, wrong-event, or already-checked-in tickets.  
  Priority: Must · Source: UR-05, N-05, US-12 · Verification: test
- **FR-16:** The system shall execute check-in atomically (single lock/transaction around count check and state update) and refuse check-in whenever the `CheckedIn` count equals the event capacity.  
  Priority: Must · Source: UR-13, N-13, US-12 · Verification: test
- **FR-17:** The system shall reject student-initiated cancellation when fewer than 24 hours remain before the event starts.  
  Priority: Must · Source: UR-06, N-06, C2, US-10 · Verification: test
- **FR-18:** The system shall change a student's own active registration to `Cancelled` on request when at least 24 hours remain before the event starts.  
  Priority: Must · Source: UR-06, N-06, C2, US-10 · Verification: test
- **FR-19:** The system shall release one place when a registration changes from `Registered` to `Cancelled`.  
  Priority: Must · Source: UR-06, UR-12, C2, US-10 · Verification: test
- **FR-20:** The system shall record a cancellation policy violation (storing `studentId`, `eventId`, `violationType` as `LateCancellation` or `NoShow`, and `timestamp`) and display flagged students to the club leader for their club's events.  
  Priority: Should · Source: UR-07, N-07 · Verification: test
- **FR-21:** The system shall restrict administrator queries on student records to the approved administrator personal-field list (`studentId`, `fullName`, `email`, `accountStatus`, `clubMemberships`, and `violationCount`), excluding `phone` unless an explicit emergency audit flag is logged.  
  Priority: Must · Source: UR-09, N-09 · Verification: inspection
- **FR-22:** The system shall show an organiser the name, student ID, email, and phone number of each student registered for their event.  
  Priority: Must · Source: UR-10, UR-11, C1 · Verification: test
- **FR-23:** The system shall produce a monthly activity report covering all clubs for the administrator, including total published events, total registrations, total check-ins, and total cancellations per club.  
  Priority: Must · Source: UR-18, N-18 · Verification: test
- **FR-24:** The system shall generate and dispatch a reminder notification (`24 hours` before event start time, +/- 15 minutes scheduler tolerance) to every student holding a `Registered` status for that event, recording a `reminderSentAt` timestamp.  
  Priority: Should · Source: UR-19, N-19, US-11 · Verification: test
- **FR-25:** The system shall show an organiser the number of students checked in for each of their events.  
  Priority: Must · Source: UR-20, N-20 · Verification: test
- **FR-26:** The system shall allow an eligible student (with a valid phone number and no duplicate registration) to join a FIFO waiting list (`Waitlisted`) when an event is at full capacity; when a `Registered` seat is cancelled at least 24 hours before event start, the system shall automatically promote the earliest `Waitlisted` student to `Registered`, issue a unique ticket ID, and record a promotion notification.  
  Priority: Should · Source: UR-21, N-21, UC-02 · Verification: test

### 3.3 Usability (Interaction Capability)
- **NFR-02:** The system shall allow a first-time student using the CLI with standard `--help` documentation to complete event browsing and registration without external assistance in <= 30 seconds (primary Release 1 CLI acceptance threshold; <= 20 seconds / <= 3 actions serves as the stretch target adapted from `QAS-03`).  
  Priority: Should · Source: UR-02, NFR-02, QAS-03 · Verification: demonstration

### 3.4 Performance
- **NFR-01:** The system shall confirm at least 95 of 100 valid check-ins within <= 1.0 second each under a load of 100 check-ins over 10 minutes (and <= 1.5 seconds per check-in under 200 check-ins over 10 minutes with simulated I/O contention per `QAS-02`).  
  Priority: Must · Source: UR-03, UR-05, NFR-01, QAS-02 · Verification: test
- **NFR-09:** The system shall return a registration result within <= 3.0 seconds for a single registration request under normal operation (up to 1,000 stored registration records).  
  Priority: Must · Source: UR-03, UR-02, NFR-09 · Verification: test

### 3.5 Reliability
- **NFR-03:** The system shall preserve 100% of previously confirmed registrations (0 data loss) after a simulated crash during a file save and restart within <= 30 seconds (`QAS-01`).  
  Priority: Must · Source: UR-02, UR-14, NFR-03, QAS-01 · Verification: test

### 3.6 Security and Privacy
- **NFR-04 (Student PII Access Isolation):** The system shall deny students access to other students' IDs, names, email addresses, and phone numbers in registration records, and block unauthorised access attempts (`QAS-04`).  
  Priority: Must · Source: UR-08, UR-10, NFR-04, QAS-04, Lab-03 · Verification: test
- **NFR-05 (Event & Club Scope Isolation):** The system shall deny organisers and club leaders access to registration details and attendance records for events or clubs they do not manage, and mask `studentId` (`e2******7`) in non-organiser summary views.  
  Priority: Must · Source: UR-08, UR-10, UR-11, NFR-05, Lab-03 (`studentId`, `name`) · Verification: inspection
- **NFR-06 (Club Membership Privacy):** The system shall prevent students from viewing another student's club membership records and retain membership records until leaving/account deletion or 6 months after graduation.  
  Priority: Must · Source: UR-08, UR-16, NFR-06, Lab-03 (`clubMemberships`) · Verification: inspection
- **NFR-07 (Administrator Field & Export Boundaries):** The system shall restrict administrator access strictly to the approved field list in `FR-21` (`studentId`, `fullName`, `email`, `accountStatus`, `clubMemberships`, `violationCount`), omit personal data from unredacted logs/exports, and purge backup files older than 30 days.  
  Priority: Must · Source: UR-08, UR-09, NFR-07, Lab-03 (`email`, `phone`, copies) · Verification: inspection
- **NFR-08 (Attendance & Data Retention):** The system shall retain identifiable attendance records for 3 months after the event before aggregating to counts only, retain student/phone records (collected as mandatory at registration per `C1`) until account deletion/withdrawal or 6 months after graduation, and never collect `dateOfBirth`, `photo`, or `facultyAndYear`.  
  Priority: Must · Source: UR-14, UR-20, NFR-08, Lab-03 (`attendance`, `phone`, dropped fields) · Verification: inspection

### 3.7 Design Constraints
- **DC-01:** Core logic and user interface shall be implemented in ISO C++20 and built with CMake as a cross-platform CLI executable targeting Linux, macOS, and Windows terminals (`QAS-06`), structured modularly so waiting-list or policy changes fit within <= 2 person-days and <= 4 files under `include/` and `src/` (`QAS-05`).  
  Priority: Must · Source: Brief, QAS-05, QAS-06 · Verification: demonstration
- **DC-02:** Persistent storage shall use local UTF-8 CSV or JSON files without external database servers.  
  Priority: Must · Source: Brief · Verification: demonstration

## 4. Verification

| Requirement ID | Verification Method | Concrete Pass / Fail Criteria |
|---|---|---|
| **FR-01** | Test | **Pass:** Command lists 100% of `Approved` events across all clubs and 0 `Pending` or `Rejected` events. **Fail:** Any unapproved event appears or an approved event is missing. |
| **FR-02** | Test | **Pass:** Created event persists all 6 fields (title, date, start time, location, capacity, description) with `Pending` status. **Fail:** Any field is missing, corrupted, or auto-approved. |
| **FR-03** | Test | **Pass:** Positive integer capacity >= 1 is saved; capacity <= 0 or non-integer returns a validation error. **Fail:** Zero/negative capacity is accepted or valid capacity is not stored. |
| **FR-04** | Test | **Pass:** New club is saved with status `Pending`; submitting a duplicate club name (case-insensitive) exits with non-zero error code and does not create a duplicate record. **Fail:** Duplicate club is created or initial status is not `Pending`. |
| **FR-05** | Test | **Pass:** Administrator command transitions `Pending` club to `Approved` or `Rejected` and persists the state. **Fail:** Non-admin succeeds or status does not persist. |
| **FR-06** | Test | **Pass:** Creating/publishing an event for a `Pending` or `Rejected` club is rejected with an error message. **Fail:** Event becomes visible to students. |
| **FR-07** | Test | **Pass:** Administrator command sets an individual event's status to `Approved` or `Rejected`. **Fail:** Status fails to update or non-admin can execute approval. |
| **FR-08** | Test | **Pass:** Event with `Pending` or `Rejected` status is excluded from student event listings (`FR-01`) and cannot be registered for. **Fail:** Unapproved event is visible or registerable. |
| **FR-09** | Test | **Pass:** Eligible student registration creates a record with status `Registered` and increments active count by 1. **Fail:** Registration record is not saved or status differs. |
| **FR-10** | Test | **Pass:** Student without a valid phone number receives a rejection error and 0 registration records are written. **Fail:** Registration succeeds without a phone number. |
| **FR-11** | Test | **Pass:** Second registration attempt by the same student for the same event (while `Registered` or `Waitlisted`) is rejected with a duplicate error. **Fail:** Duplicate active registration is stored. |
| **FR-12** | Test | **Pass:** Registration attempt where `current_time >= event.start_time` is rejected with a past-event error. **Fail:** Registration succeeds at or after start time. |
| **FR-13** | Test | **Pass:** When `active_count == capacity`, subsequent registration is rejected (`Full`), and 10 concurrent registration attempts for 1 remaining seat produce exactly 1 `Registered` and 9 rejections. **Fail:** `active_count` exceeds `capacity`. |
| **FR-14** | Test | **Pass:** Across 50 registrations, every ticket matches `^TKT-[A-Za-z0-9_-]+-[0-9]{6}$` and 100% of ticket IDs are unique. **Fail:** Any ticket violates the format or duplicates an existing ID. |
| **FR-15** | Test | **Pass:** Valid `Registered` ticket transitions to `CheckedIn` once; invalid, `Cancelled`, wrong-event, or already-`CheckedIn` tickets return rejection errors without changing state. **Fail:** Any invalid/duplicate ticket checks in. |
| **FR-16** | Test | **Pass:** Concurrent check-in attempts when `CheckedIn == capacity` refuse all excess check-ins so `CheckedIn <= capacity` always holds. **Fail:** `CheckedIn` exceeds event `capacity`. |
| **FR-17** | Test | **Pass:** Student cancellation at `start_time - 23h59m` is rejected and registration remains `Registered`. **Fail:** Cancellation succeeds inside the 24-hour window. |
| **FR-18** | Test | **Pass:** Student cancellation at `start_time - 24h00m` or earlier transitions status to `Cancelled`. **Fail:** Valid cancellation >= 24 hours before start is rejected. |
| **FR-19** | Test | **Pass:** Cancelling a `Registered` seat reduces occupied seats by 1, allowing 1 new registration (or automatic waitlist promotion). **Fail:** Freed seat remains locked. |
| **FR-20** | Test | **Pass:** A recorded `NoShow` or `LateCancellation` appears in the club leader's violation list with `studentId`, `eventId`, `violationType`, and `timestamp`. **Fail:** Violation is missing or visible to other clubs' leaders. |
| **FR-21** | Inspection | **Pass:** Code and CLI output inspection confirm administrator queries return only `{studentId, fullName, email, accountStatus, clubMemberships, violationCount}` and exclude `phone` by default. **Fail:** Any unapproved personal field is exposed. |
| **FR-22** | Test | **Pass:** Organiser roster output for their own event displays `fullName`, `studentId`, `email`, and `phone` for every `Registered` student. **Fail:** Any of the 4 fields is missing or another event's roster is shown. |
| **FR-23** | Test | **Pass:** Monthly report command outputs accurate counts of published events, registrations, check-ins, and cancellations grouped by club for the target YYYY-MM period. **Fail:** Counts do not match stored records or any club is omitted. |
| **FR-24** | Test | **Pass:** Triggering the reminder job at `start_time - 24h` dispatches reminders to 100% of `Registered` students (setting `reminderSentAt`) and 0 `Cancelled` or `Waitlisted` students. **Fail:** Cancelled student receives a reminder or active student is missed. |
| **FR-25** | Test | **Pass:** Organiser attendance summary displays exact `CheckedIn` count matching the number of `CheckedIn` records for that event. **Fail:** Displayed count differs from stored `CheckedIn` records. |
| **FR-26** | Test | **Pass:** When event is full, student joins waitlist (`Waitlisted`) without altering confirmed count; when a `Registered` student cancels >= 24 h before start, the earliest `Waitlisted` student automatically becomes `Registered` with a new unique ticket ID. **Fail:** Waitlist order is non-FIFO or promotion fails to issue a ticket ID. |
| **NFR-01** | Test | **Pass:** Automated benchmark of 100 check-ins over 10 minutes completes >= 95% in <= 1.0 s each, and 200 check-ins over 10 minutes complete 100% in <= 1.5 s each. **Fail:** Latency exceeds thresholds. |
| **NFR-02** | Demonstration | **Pass:** At least 4 of 5 first-time test users complete CLI registration using `--help` in <= 30 seconds without facilitator intervention. **Fail:** Median completion time exceeds 30 seconds or requires external help. |
| **NFR-03** | Test | **Pass:** Killing the process mid-write during registration save and restarting recovers within <= 30 seconds with 100% of previously confirmed registrations intact and no corrupted CSV/JSON files. **Fail:** Any confirmed registration is lost or storage fails to parse. |
| **NFR-04** | Test | **Pass:** Student-role CLI commands attempting to query another student's registration or PII exit with an authorisation error and return 0 PII fields. **Fail:** Any other student's PII is returned. |
| **NFR-05** | Inspection | **Pass:** Non-organiser views mask `studentId` as `e2******7` and block access to events/clubs outside the user's ownership scope. **Fail:** Full `studentId` leaks in masked views or cross-club data is accessible. |
| **NFR-06** | Inspection | **Pass:** Student queries for other students' club memberships are denied, and retention cleanup purges memberships past deletion or 6 months post-graduation. **Fail:** Cross-student membership is visible or expired records remain. |
| **NFR-07** | Inspection | **Pass:** Logs and standard exports contain 0 unredacted PII fields, admin queries return only `FR-21` approved fields, and backup retention script deletes backups > 30 days old. **Fail:** PII appears in logs/exports or stale backups persist. |
| **NFR-08** | Inspection | **Pass:** Schema contains no `dateOfBirth`, `photo`, or `facultyAndYear` columns; attendance records older than 3 months are aggregated to counts; student/phone records follow retention policy. **Fail:** Prohibited fields exist or identifiable attendance persists past 3 months. |
| **DC-01** | Demonstration | **Pass:** Project compiles cleanly with CMake using `-std=c++20` with zero errors and runs CLI commands on target terminal environments. **Fail:** Build fails under C++20 or requires non-CLI GUI runtime. |
| **DC-02** | Demonstration | **Pass:** All state persists solely to local CSV/JSON files and survives full process termination and restart without external database services. **Fail:** External DB dependency is required or state is memory-only. |

## 5. Appendices

### 5.1 Assumptions and Dependencies
- System clock timestamps used to evaluate past-event checks, the 24-hour cancellation window, and 24-hour pre-event reminders are synchronised and accurate in the test and runtime environments.
- Client conflict decisions `C1` (mandatory phone number for event registration), `C2` (24-hour cancellation cutoff), and `C3` (individual administrator approval per event) were confirmed with **Pin Seavmuy** on `2026-12-04`.
- **Pre-Event Reminder Lead Time (`FR-24` / `US-11`):** The 24-hour lead time prior to event start (`+/- 15` minutes tolerance) is recorded as a Release 1 operational assumption pending explicit confirmation from client **Pin Seavmuy**.
- **`lab03/data-inventory.md` Alignment (`REV-05`):** Earlier draft notes in Lab 03 listing `phone` as optional were superseded by client decision `C1` (`2026-12-04`); `phone` is mandatory for student event registration (`FR-10`, `NFR-08`) and retained under the student account lifecycle (until account deletion/withdrawal or 6 months after graduation).

### 5.2 Glossary
- **Active Registration:** A registration in `Registered` state that counts toward event capacity until cancelled or checked in.
- **Atomic Check-In / Registration:** A concurrency-safe operation that validates available capacity and updates registration state as a single indivisible step so capacity is never exceeded.
- **No-Show:** A student with a `Registered` registration who does not check in by the end of the event, triggering a cancellation policy violation (`FR-20`).
- **Redacted Output:** Log or export output that masks or excludes personal identifiers so sensitive student data is not exposed.