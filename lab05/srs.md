# ITC Club Hub · Software Requirements Specification
Structure adapted from ISO/IEC/IEEE 29148:2018

| Version | Date | Author | Change |
|---------|------|--------|--------|
| 0.1 | 2026-12-13 | Team SteavInMotion | Initial draft from requirements.md, conflicts.md, user-stories.md, and use-case-register.md |
| 1.0 | 2026-12-14 | Team SteavInMotion | Baseline after peer review |

## 1. Introduction

### 1.1 Purpose
This Software Requirements Specification (SRS) defines the functional requirements, non-functional quality requirements, external interfaces, data/privacy controls, and verification criteria for **ITC Club Hub** (Release 1). It is intended for the **SteavInMotion** development team, the Product Owner, the client (**Pin Seavmuy**), the teaching assistant, and partner peer-review teams.

### 1.2 Scope
* **In Scope (Release 1):**
  * Club registration (`Pending` status) and administrator approval or rejection.
  * Event creation by approved clubs and individual administrator approval prior to student visibility (`C3`).
  * Browsing published events across clubs, student event registration with unique ticket IDs, and duplicate, past-event, and capacity checks.
  * Student cancellation up to 24 hours before event start (`C2`), freeing one seat, and door check-in via ticket ID.
  * Role-aware access to registration/attendance records, monthly activity reporting, and persistent storage via CLI and CSV/JSON files.
* **Out of Scope (Release 1):**
  * Online ticket payments, fees, or financial transactions.
  * Real-time in-app chat or messaging between students and organisers.
  * Direct integration with external university room-booking or registrar ERP systems.
  * Deferred or open-rule items noted in `requirements.md` and `user-stories.md` where details remain to be confirmed with the client (waiting-list story execution under `FR-26`, cancellation-violation rules under `FR-20`, and the administrator personal-field list under `FR-21` / `NFR-07`).

### 1.3 Product Overview
* **Users:** Student, Club Leader, Event Organiser, and Administrator.
* **Main Functions:** Manage club approval and individual event approval; publish events; register, cancel, and check in students; track event attendance; and generate monthly club activity reports.
* **Limitations & Context:** Built around a C++20 core and CLI workflows with CSV/JSON persistence over a two-sprint schedule; must tolerate intermittent venue Wi-Fi and save interruptions while protecting personal data according to role and retention policies.

### 1.4 Definitions
1. **Club:** A student organisation registered in ITC Club Hub.
2. **Event:** A scheduled club activity with title, date, start time, location, capacity, and description.
3. **Registration:** A record linking a student and an event with its current status (such as `Registered`, `Cancelled`, `CheckedIn`, or `Waitlisted`).
4. **Ticket ID:** A unique identifier issued upon successful registration and used by an organiser during event check-in.
5. **Check-in:** Verifying an active registration for an event and recording arrival at the door against event capacity.
6. **Waiting List:** A queue of students who request entry when an event has reached its capacity limit.
7. **Organiser:** A person authorised to manage an event's registration list and check in attendees at the door.
8. **24-Hour Cancellation Cutoff:** The deadline 24 hours before event start time governing standard student cancellations (`C2`).

## 2. References
1. **ISO/IEC/IEEE 29148:2018** — Systems and software engineering — Life cycle processes — Requirements engineering.
2. **ISO/IEC 25010** — Systems and software quality requirements and evaluation (SQuaRE) quality categories.
3. **`lab02/quality-scenarios.md`** — Quality attribute scenarios (`QAS-01` to `QAS-06`).
4. **`lab03/data-inventory.md`** — Personal data inventory, field retention/access rules, copy policies, and phone lifecycle.
5. **`lab05/requirements.md`** — Classified user requirements (`UR-01` to `UR-21`), functional requirements (`FR-01` to `FR-26`), and non-functional requirements (`NFR-01` to `NFR-09`).
6. **`lab05/conflicts.md`** — Resolved conflicts `C1`, `C2`, and `C3` agreed with client Pin Seavmuy (`2026-12-04`).
7. **`lab05/user-stories.md` & `lab05/use-case-register.md`** — User stories (`US-01` to `US-12`) and use case `UC-02`.

## 3. Specific Requirements

### 3.1 External Interfaces
* **Command-Line Interface (CLI):** Accepts commands for club/event management, registration, cancellation, check-in, and reporting, returning clear status or error messages.
* **File Storage Interface:** Reads and writes persistent records in CSV or JSON files (such as `data/students.csv`, `data/memberships.csv`, and `data/registrations.csv`).

### 3.2 Functions
* **FR-01:** The system shall display published events from all clubs in one list.  
  Priority: Must · Source: UR-01, N-01, US-05 · Verification: test
* **FR-02:** The system shall allow a club leader to create an event with a title, date, start time, location, capacity, and description.  
  Priority: Must · Source: UR-15, N-15, US-03 · Verification: test
* **FR-03:** The system shall allow a club leader to set the attendance limit for each of their club's events.  
  Priority: Must · Source: UR-12, N-12, US-03 · Verification: test
* **FR-04:** The system shall record a newly submitted club with the status `Pending` and reject duplicate club names.  
  Priority: Must · Source: UR-16, N-16, US-01 · Verification: test
* **FR-05:** The system shall allow an administrator to approve or reject a `Pending` club.  
  Priority: Must · Source: UR-17, N-17, US-02 · Verification: test
* **FR-06:** The system shall block event publication if the club is not approved.  
  Priority: Must · Source: UR-15, UR-17, C3, US-03 · Verification: test
* **FR-07:** The system shall allow an administrator to approve or reject an individual event before publication.  
  Priority: Must · Source: UR-15, C3, US-04 · Verification: test
* **FR-08:** The system shall block event publication until an administrator has approved that event.  
  Priority: Must · Source: UR-15, C3, US-04, US-05 · Verification: test
* **FR-09:** The system shall create a registration with the status `Registered` when an eligible student successfully registers for a published event.  
  Priority: Must · Source: UR-02, N-02, UC-02, US-06 · Verification: test
* **FR-10:** The system shall reject registration if the student has not provided a phone number.  
  Priority: Must · Source: UR-11, N-11, C1, US-06 · Verification: test
* **FR-11:** The system shall reject a second active registration for the same student and event.  
  Priority: Must · Source: UR-02, UC-02, US-07 · Verification: test
* **FR-12:** The system shall reject registration for an event whose start time has passed.  
  Priority: Must · Source: UR-02, UC-02, US-08 · Verification: test
* **FR-13:** The system shall reject any registration that would exceed the event capacity, including simultaneous requests for the last place.  
  Priority: Must · Source: UR-02, UR-12, N-13, UC-02, US-09 · Verification: test
* **FR-14:** The system shall issue a unique ticket ID for each successful registration.  
  Priority: Must · Source: UR-04, N-04, US-06 · Verification: test
* **FR-15:** The system shall allow the event organiser to check in a registered student using a valid ticket ID for that event and reject invalid, inactive, or duplicate check-ins.  
  Priority: Must · Source: UR-05, N-05, US-12 · Verification: test
* **FR-16:** The system shall refuse check-in when the number of students already checked in equals the event capacity.  
  Priority: Must · Source: UR-13, N-13, US-12 · Verification: test
* **FR-17:** The system shall reject cancellation when fewer than 24 hours remain before the event starts.  
  Priority: Must · Source: UR-06, N-06, C2, US-10 · Verification: test
* **FR-18:** The system shall change a student's own active registration to `Cancelled` on request when at least 24 hours remain before the event starts.  
  Priority: Must · Source: UR-06, N-06, C2, US-10 · Verification: test
* **FR-19:** The system shall release one place when a registration changes from `Registered` to `Cancelled`.  
  Priority: Must · Source: UR-06, UR-12, C2, US-10 · Verification: test
* **FR-20:** The system shall show a club leader the students flagged for cancellation policy violations at their club's events, subject to the agreed violation rule.  
  Priority: Should · Source: UR-07, N-07 · Verification: test
* **FR-21:** The system shall allow administrators to view student fields authorised for their role.  
  Priority: Must · Source: UR-09, N-09 · Verification: inspection
* **FR-22:** The system shall show an organiser the name, student ID, email, and phone number of each student registered for their event.  
  Priority: Must · Source: UR-10, UR-11, C1 · Verification: test
* **FR-23:** The system shall produce a monthly activity report covering all clubs for the administrator.  
  Priority: Must · Source: UR-18, N-18 · Verification: test
* **FR-24:** The system shall send a reminder before the event starts to each student who still has an active registration.  
  Priority: Should · Source: UR-19, N-19, US-11 · Verification: test
* **FR-25:** The system shall show an organiser the number of students checked in for each of their events.  
  Priority: Must · Source: UR-20, N-20 · Verification: test
* **FR-26:** The system shall allow a student to join the waiting list for a full event without occupying a confirmed place.  
  Priority: Should · Source: UR-21, N-21, UC-02 · Verification: test

### 3.3 Usability (Interaction Capability)
* **NFR-02:** The system shall allow a first-time student to complete registration without assistance in under 30 seconds in a timed trial (and within <= 20 seconds / <= 3 taps on mobile per `QAS-03`).  
  Priority: Should · Source: UR-02, NFR-02, QAS-03 · Verification: demonstration

### 3.4 Performance
* **NFR-01:** The system shall confirm at least 95 of 100 valid check-ins within 1 second each when 100 students check in over 10 minutes (and within <= 1.5 seconds per scan under 200 arrivals in 10 minutes with weak/overloaded Wi-Fi per `QAS-02`).  
  Priority: Must · Source: UR-03, UR-05, NFR-01, QAS-02 · Verification: test
* **NFR-09:** The system shall return a registration result within 3 seconds for a single registration request under normal operation.  
  Priority: Must · Source: UR-03, UR-02, NFR-09 · Verification: test

### 3.5 Reliability
* **NFR-03:** The system shall preserve every previously confirmed registration after a crash during a save and subsequent restart (with recovery/failover within <= 30 seconds downtime and 0 data loss for confirmed registrations per `QAS-01`).  
  Priority: Must · Source: UR-02, UR-14, NFR-03, QAS-01 · Verification: test

### 3.6 Security and Privacy
* **NFR-04 (Student PII Access Isolation):** The system shall deny students access to other students' IDs, names, email addresses, and phone numbers in registration records, and block unauthorised access attempts (`QAS-04`).  
  Priority: Must · Source: UR-08, UR-10, NFR-04, QAS-04, Lab-03 · Verification: test
* **NFR-05 (Event & Club Scope Isolation):** The system shall deny organisers and club leaders access to registration details and attendance records for events or clubs they do not manage, and mask `studentId` (`e2******7`) where applicable.  
  Priority: Must · Source: UR-08, UR-10, UR-11, NFR-05, Lab-03 (`studentId`, `name`) · Verification: inspection
* **NFR-06 (Club Membership Privacy):** The system shall prevent students from viewing another student's club membership records and keep membership retention until leaving/account deletion or 6 months after graduation.  
  Priority: Must · Source: UR-08, UR-16, NFR-06, Lab-03 (`clubMemberships`) · Verification: inspection
* **NFR-07 (Administrator Field & Export Boundaries):** The system shall deny administrators access to any personal field outside the approved administrator field list, omit personal data from unredacted logs/exports, and expire backups within 30 days.  
  Priority: Must · Source: UR-08, UR-09, NFR-07, Lab-03 (`email`, `phone`, copies) · Verification: inspection
* **NFR-08 (Attendance & Data Retention):** The system shall retain identifiable attendance records for 3 months after the event before aggregating to counts only, retain student/phone records until account deletion/withdrawal or 6 months after graduation, and not collect `dateOfBirth`, `photo`, or `facultyAndYear`.  
  Priority: Must · Source: UR-14, UR-20, NFR-08, Lab-03 (`attendance`, `phone`, dropped fields) · Verification: inspection

### 3.7 Design Constraints
* **DC-01:** Core logic shall be implemented in C++20 with CMake builds (supporting modular changes such as adding waiting-list behaviour within <= 2 person-days and <= 4 files under `include/` and `src/` per `QAS-05`, and cross-platform client targets per `QAS-06`).  
  Priority: Must · Source: Brief, QAS-05, QAS-06 · Verification: demonstration
* **DC-02:** Persistent storage shall use CSV or JSON files and support CLI execution.  
  Priority: Must · Source: Brief · Verification: demonstration

## 4. Verification

| Requirement ID | Verification Method | Verification Procedure / Notes |
|---|---|---|
| **FR-01** | Test | Verify published events across clubs appear in the event list while unapproved/rejected events do not. |
| **FR-02** | Test | Create an event with title, date, start time, location, capacity, and description; verify fields are stored. |
| **FR-03** | Test | Set event capacity limit and verify the limit is recorded on the event. |
| **FR-04** | Test | Submit a new club (`Pending`) and attempt a duplicate club name; verify rejection. |
| **FR-05** | Test | Approve or reject a `Pending` club as administrator and verify status update. |
| **FR-06** | Test | Attempt event publication for an unapproved club; verify publication is blocked. |
| **FR-07** | Test | Approve or reject an individual event as administrator prior to publication. |
| **FR-08** | Test | Verify an unapproved event does not appear in the student event list. |
| **FR-09** | Test | Register an eligible student for a published event; verify status becomes `Registered`. |
| **FR-10** | Test | Attempt registration without a phone number; verify rejection per `C1`. |
| **FR-11** | Test | Attempt a second active registration for the same student and event; verify rejection. |
| **FR-12** | Test | Attempt registration for an event whose start time is in the past; verify rejection. |
| **FR-13** | Test | Register up to capacity and test full-capacity / simultaneous last-seat requests; verify rejection. |
| **FR-14** | Test | Register two students and verify each receives a distinct, non-empty ticket ID. |
| **FR-15** | Test | Check in a valid `Registered` ticket ID (`CheckedIn`) and test invalid/inactive/duplicate tickets. |
| **FR-16** | Test | Attempt check-in when checked-in count equals capacity; verify refusal. |
| **FR-17** | Test | Attempt cancellation with < 24 hours remaining (e.g., 23 h 59 min before start); verify rejection. |
| **FR-18** | Test | Cancel active registration with >= 24 hours remaining (e.g., exactly 24 h before start); verify `Cancelled`. |
| **FR-19** | Test | Cancel a registration and verify one seat becomes available for another student. |
| **FR-20** | Test | Verify club leader view of flagged policy violators once the violation rule is confirmed. |
| **FR-21** | Inspection | Inspect role-access rules and field list for administrator queries. |
| **FR-22** | Test | Verify organiser sees registered student name, student ID, email, and phone for their event. |
| **FR-23** | Test | Generate monthly activity report across clubs for administrator and verify club counts. |
| **FR-24** | Test | Verify active registrants receive a pre-event reminder and cancelled students do not. |
| **FR-25** | Test | Verify organiser sees checked-in count and attendance status for their event. |
| **FR-26** | Test | Verify waiting-list join behaviour on a full event without consuming a confirmed seat. |
| **NFR-01** | Test | Benchmark check-in latency across 100 check-ins / 10 min (95% <= 1 s) and 200 arrivals / 10 min (<= 1.5 s). |
| **NFR-02** | Demonstration | Time novice students completing registration without assistance (< 30 s / <= 20 s target). |
| **NFR-03** | Test | Simulate save interruption/crash and restart; verify all confirmed registrations remain intact. |
| **NFR-04 .. NFR-08** | Inspection & Test | Audit `lab03/data-inventory.md` rules (masking, retention, non-collected fields, redaction) and access controls. |
| **DC-01 .. DC-02** | Demonstration | Build with CMake in C++20 and run CLI commands against CSV/JSON files. |

## 5. Appendices

### 5.1 Assumptions and Dependencies
* System clock timestamps used to evaluate past-event checks and the 24-hour cancellation window are accurate in the test and runtime environments.
* Client conflict decisions `C1`, `C2`, and `C3` were agreed with **Pin Seavmuy** on `2026-12-04`; open details noted in `requirements.md` and `user-stories.md` (ticket ID format, violation rule, reminder lead time, and reconciliation of `C1` mandatory phone vs. `lab03` optional phone notes) are tracked for confirmation.

### 5.2 Glossary
* **Active Registration:** A registration in `Registered` state that counts toward event capacity until cancelled or checked in.
* **No-Show:** A student with a `Registered` (or uncancelled) registration who does not check in for the event.
* **Redacted Output:** Log or export output that masks or excludes personal identifiers so sensitive student data is not exposed.