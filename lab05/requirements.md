# Requirements (classified) – ITC Club Hub

Version 0.2 | 2026-12-12 | Team SteavInMotion | 
## User requirements

F describes a user action or business rule. NF describes a quality or constraint. The Needs column links each statement to raw-needs.csv.

| ID | Statement | Needs | Type |
|---|---|---|---|
| UR-01 | A student can browse events from all clubs in one place. | N-01 | F |
| UR-02 | A student can register for an event. | N-02, N-15 | F |
| UR-03 | Users receive a response in about 1–3 seconds for the action discussed in Q5. The action needs confirmation. | N-03 | NF |
| UR-04 | A student receives a ticket ID after successful registration. | N-04 | F |
| UR-05 | An organiser can check in a registered student at the door using the ticket ID. | N-05 | F |
| UR-06 | A student can cancel a registration when at least 24 hours remain before the event starts. | N-06 | F |
| UR-07 | A club leader can identify students who violate the cancellation policy for the club’s events. | N-07 | F |
| UR-08 | A student’s personal details remain private from other students and leaders of other clubs. | N-08 | NF |
| UR-09 | An administrator can view student personal information. | N-09 | F |
| UR-10 | An organiser can view the name, student ID and email of each student registered for an event they organise. | N-10 | F |
| UR-11 | A student must provide a phone number to register so the event organiser can contact them. | N-11 | F |
| UR-12 | A club leader can set the maximum number of attendees for each event. | N-12 | F |
| UR-13 | An organiser must refuse further entry once attendance reaches the event capacity. | N-13 | F |
| UR-14 | The club needs student records to remain available for an agreed retention period. | N-14 | NF |
| UR-15 | A club leader can create an event for their club. | N-15 | F |
| UR-16 | A club leader can submit a club registration for administrator approval. | N-16 | F |
| UR-17 | An administrator can approve or reject a club registration. | N-17 | F |
| UR-18 | An administrator can view a monthly activity report covering all clubs. | N-18 | F |
| UR-19 | A registered student receives a reminder before the event starts. | N-19 | F |
| UR-20 | An organiser can view attendance for each event they organise. | N-20 | F |
| UR-21 | A student can join a waiting list when an event is full. | N-21 | F |

## System requirements

Each row links to its parent user requirement in the Refines column. FR means functional requirement. NFR means non-functional requirement.

### Functional requirements

| ID | Requirement | Refines | Category |
|---|---|---|---|
| FR-01 | The system shall display published events from all clubs in one list. | UR-01 | – |
| FR-02 | The system shall allow a club leader to create an event with a title, date, start time, location, capacity and description. | UR-15 | – |
| FR-03 | The system shall allow a club leader to set the attendance limit for each of their club’s events. | UR-12 | – |
| FR-04 | The system shall record a newly submitted club with the status Pending. | UR-16 | – |
| FR-05 | The system shall allow an administrator to approve or reject a pending club. | UR-17 | – |
| FR-06 | The system shall block publication if the club is not approved. | UR-15, UR-17 | – |
| FR-07 | The system shall allow an administrator to approve or reject an individual event before publication (C3). | UR-15 | – |
| FR-08 | The system shall block publication until an administrator has approved that event (C3). | UR-15 | – |
| FR-09 | The system shall create a registration with the status Registered when an eligible student successfully registers for a published event. | UR-02 | – |
| FR-10 | The system shall reject registration if the student has not provided a phone number (C1). | UR-11 | – |
| FR-11 | The system shall reject a second active registration for the same student and event. | UR-02 | – |
| FR-12 | The system shall reject registration for an event whose start time has passed. | UR-02 | – |
| FR-13 | The system shall reject any registration that would exceed the event capacity, including simultaneous requests for the last place. | UR-02, UR-12 | – |
| FR-14 | The system shall issue a unique ticket ID for each successful registration. | UR-04 | – |
| FR-15 | The system shall allow the event organiser to check in a registered student using a valid ticket ID for that event. | UR-05 | – |
| FR-16 | The system shall refuse check-in when the number of students already checked in equals the event capacity. | UR-13 | – |
| FR-17 | The system shall reject cancellation when fewer than 24 hours remain before the event starts (C2). | UR-06 | – |
| FR-18 | The system shall change a student’s own active registration to Cancelled on request when at least 24 hours remain (C2). | UR-06 | – |
| FR-19 | The system shall release one place when a registration changes from Registered to Cancelled. | UR-06, UR-12 | – |
| FR-20 | The system shall show a club leader the students flagged for cancellation policy violations at their club’s events, subject to the agreed violation rule. | UR-07 | – |
| FR-21 | The system shall allow administrators to view student fields authorised for their role. | UR-09 | – |
| FR-22 | The system shall show an organiser the name, student ID, email and phone number of each student registered for their event (C1). | UR-10, UR-11 | – |
| FR-23 | The system shall produce a monthly activity report covering all clubs for the administrator. | UR-18 | – |
| FR-24 | The system shall send a reminder before the event starts to each student who still has an active registration. | UR-19 | – |
| FR-25 | The system shall show an organiser the number of students checked in for each of their events. | UR-20 | – |
| FR-26 | The system shall allow a student to join the waiting list for a full event without occupying a confirmed place. | UR-21 | – |

### Non-functional requirements

| ID | Requirement | Refines | Category |
|---|---|---|---|
| NFR-01 | The system shall confirm at least 95 of 100 valid check-ins within 1 second each when 100 students check in over 10 minutes. | UR-03, UR-05 | Performance efficiency |
| NFR-02 | The system shall allow a first-time student to complete registration without assistance in under 30 seconds in a timed trial. | UR-02 | Interaction capability |
| NFR-03 | The system shall preserve every previously confirmed registration after a crash during a save and subsequent restart. | UR-02, UR-14 | Reliability |
| NFR-04 | The system shall deny students access to other students’ IDs, names, email addresses and phone numbers in registration records. | UR-08, UR-10 | Security and privacy |
| NFR-05 | The system shall deny organisers and club leaders access to registration details and attendance records for events they do not manage. | UR-08, UR-10, UR-11 | Security and privacy |
| NFR-06 | The system shall prevent students from viewing another student’s club membership records. | UR-08, UR-16 | Security and privacy |
| NFR-07 | The system shall deny administrators access to any personal field outside the approved administrator field list. | UR-08, UR-09 | Security and privacy |
| NFR-08 | The system shall retain identifiable attendance records through the end of the academic year and delete them at the year boundary. | UR-14, UR-20 | Security and privacy |
| NFR-09 | The system shall return a registration result within 3 seconds for a single registration request under normal operation. | UR-03, UR-02 | Performance efficiency |

### Sources and assumptions

- **Lab-05 brief, page 3.** The five business rules map to FR-06 (approved club), FR-11 (duplicates), FR-12 (past events), FR-13 (capacity) and FR-17–18 (cancellation).
- **Lab-02 fallback, Lab-05 page 2.** NFR-01–03 cover check-in speed, first-time registration and crash recovery. The 30-second target in NFR-02 is provisional. Confirm it against the team’s original scenario.
- **Lab-03 fallback, Lab-05 pages 2–3.** NFR-04–08 cover student ID, name, email, phone, membership and attendance. Membership restrictions and deletion at the year boundary are proposals. Confirm retention periods for the other fields and the administrator field list before testing FR-21 and NFR-07.
- **Interview Q5.** NFR-09 is a proposed interpretation of the 1–3 second answer. Confirm whether it applies to registration. Keep the check-in benchmark separate.
- **Team choices.** C1 affects FR-10 and FR-22. C2 affects FR-17–18. C3 adds FR-07–08 to event creation under UR-15. Club approval and event approval are separate checks.
- **Open details.** Confirm ticket identification for FR-14–15, the violation rule for FR-20 and reminder timing for FR-24. A rejected late cancellation alone does not establish a policy violation.

## Rejected or deferred needs

| Need | Reason |
|---|---|
| None | All 21 needs are represented in the draft. The waiting list is a Should feature in the brief. |

## Decisions and questions for review

- **N-15** : covers both event creation and registration. Demonstrate UR-15 and UR-02 together at the first demo.
- **Q5 (UR-03)** : Does the timing apply to registration, check-in or both? Is 3 seconds the maximum, and under what load?
- **Q6 (UR-04 and UR-05)** : Is the ticket ID the registration ID? Confirm that organisers use it for check-in. The team inferred this step.
- **Q11 (UR-06 and UR-07)** : The team selected a 24-hour cutoff (C2). Cancellation is allowed exactly 24 hours before the start. What counts as a violation, and which details may a leader see?
- **Q10 and Q3 (UR-08, UR-09 and UR-14)** : Confirm which fields administrators may see, how long each record is kept and when it is deleted.
- **Q9 (UR-11)** : The team selected mandatory phone numbers (C1). Confirm the registration step, purpose and access with the client because the brief makes phone numbers optional.
- **C3** : The team wants administrator approval before every event is published. Record this separately in the conflict log. N-17 covers club approval only.

All three conflict decisions (C1, C2 and C3) were approved by the client, Pin Seavmuy, on 2026-12-04.