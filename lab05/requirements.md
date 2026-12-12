# Requirements (classified) – ITC Club Hub

Version 0.1 | 2026-12-12 | Team SteavInMotion | 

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

Client confirmation of the conflict decisions is pending.
