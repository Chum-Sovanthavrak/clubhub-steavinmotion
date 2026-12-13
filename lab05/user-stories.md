# User stories · ITC Club Hub
Version 0.3 · 2026-12-13 · Team SteavInMotion

## Business rule coverage

| Business rule | Story | Scenarios |
|---|---|---|
| Capacity cannot be exceeded | US-09 | 30 of 30 registered; last place requested twice |
| A student cannot register twice for the same event | US-07 | already Registered |
| Cancellation closes 24 hours before the start | US-10 | exactly 24 h left (accepted); 23 h 59 min left (rejected) |
| Events in the past cannot be registered for | US-08 | 13:59 accepted; 14:01 rejected |
| Only approved clubs can publish events | US-03 | Pending club rejected |

---

### US-01 · Register a club
**As a** club leader **I want** to register my club **so that** it can publish events once it is approved.
Priority: TBD · Source: FR-04, FR-27 · Size: TBD

```gherkin
Scenario: New club is pending
  Given no club named "Robotics Club" exists
  When I register "Robotics Club" with a description and my student ID
  Then the club status is Pending
  And the administrator sees "Robotics Club" in the list of clubs to approve

Scenario: Duplicate club name
  Given a club named "Robotics Club" exists
  When I register "Robotics Club"
  Then the registration is rejected with "Club name already used"
  And the number of clubs stays the same
```

### US-02 · Approve or reject a club
**As an** administrator **I want** to approve or reject a pending club **so that** only legitimate clubs organise events.
Priority: TBD · Source: FR-05, FR-06 · Size: TBD

```gherkin
Scenario: Approve a pending club
  Given the club "Robotics Club" has status Pending
  When I approve "Robotics Club"
  Then the club status is Approved
  And "Robotics Club" no longer appears in the list of clubs to approve

Scenario: Reject a pending club
  Given the club "Robotics Club" has status Pending
  When I reject "Robotics Club"
  Then the club status is Rejected
  And the club leader sees the status Rejected
```

### US-03 · Submit an event for review
**As a** club leader **I want** to create an event with title, date, time, location, capacity and description **so that** the administrator can approve it and students can register.
Priority: TBD · Source: FR-02, FR-03, FR-06, FR-08 · Size: TBD

```gherkin
Scenario: Approved club submits an event
  Given the club "Robotics Club" has status Approved
  When I create the event "Arduino 101" on 2026-12-18 at 14:00 in room "F-201" with capacity 30 and a description
  Then the event is saved with capacity 30
  And the event is not visible in the student event list
  And the administrator sees "Arduino 101" in the list of events to approve

Scenario: Club that is not approved cannot publish
  Given the club "Chess Club" has status Pending
  When I create the event "Chess Night" on 2026-12-19 at 18:00 with capacity 20
  Then the event is rejected with "Only approved clubs can publish events"
  And the number of events of "Chess Club" stays 0
```

### US-04 · Approve or reject an event
**As an** administrator **I want** to approve or reject each event before it becomes visible **so that** I can spot problems in an announcement before students see it.
Priority: TBD · Source: FR-07, FR-08 · Size: TBD

```gherkin
Scenario: Approve an event
  Given the event "Arduino 101" is waiting for approval
  When I approve "Arduino 101"
  Then "Arduino 101" appears in the student event list

Scenario: Reject an event
  Given the event "Arduino 101" is waiting for approval
  When I reject "Arduino 101"
  Then "Arduino 101" does not appear in the student event list
  And the club leader sees that the event was rejected
```

### US-05 · Browse events
**As a** student **I want** to see the events of all clubs in one list **so that** I can choose what to attend without visiting several pages.
Priority: TBD · Source: FR-01 · Size: TBD

```gherkin
Scenario: Events of several clubs in one list
  Given the approved event "Arduino 101" of "Robotics Club" starts 2026-12-18 at 14:00
  And the approved event "Hackathon kickoff" of "IT Club" starts 2026-12-19 at 09:00
  When I open the event list
  Then the list shows 2 events
  And each entry shows its title, date and start time

Scenario: Unapproved event is hidden
  Given the event "Chess Night" is waiting for approval
  When I open the event list
  Then "Chess Night" is not in the list
```

### US-06 · Register for an event and get a ticket ID
**As a** student **I want** to register for an event with my phone number and receive a ticket ID **so that** I get a place, the organiser can reach me and I can identify myself at the door.
Priority: TBD · Source: FR-09, FR-10, FR-14 · Size: TBD

```gherkin
Scenario: Successful registration with ticket ID
  Given the event "Arduino 101" starts 2026-12-18 at 14:00 with capacity 30 and 12 registered
  And student 2025001 has no registration for it
  And the current time is 2026-12-16 10:00
  When student 2025001 registers with phone number "012345678"
  Then the Registration status is Registered
  And the message "Registration confirmed" is shown with a ticket ID linked to "Arduino 101"
  And the number of registered students is 13

Scenario: Phone number missing
  Given the event "Arduino 101" has 12 registered students
  When student 2025001 registers without a phone number
  Then the registration is rejected with "Phone number is required"
  And the number of registered students stays 12

Scenario: Ticket IDs are unique
  Given students 2025001 and 2025002 register successfully for "Arduino 101"
  Then their two ticket IDs are different
```

### US-07 · Prevent double registration
**As a** student **I want** the system to stop me from registering twice for the same event **so that** I do not take two places by mistake.
Priority: TBD · Source: FR-11 · Size: TBD

```gherkin
Scenario: Second registration is rejected
  Given student 2025001 has a Registered registration for "Arduino 101"
  When student 2025001 registers for "Arduino 101" again
  Then the registration is rejected with "Already registered"
  And student 2025001 has exactly 1 active registration for "Arduino 101"

Scenario: Registering again after cancelling
  Given student 2025001 has a Cancelled registration for "Arduino 101"
  And the event has free places and starts in the future
  When student 2025001 registers for "Arduino 101"
  Then a new Registration with status Registered is created
```

### US-08 · Reject registration for past events
**As a** student **I want** to be told when an event has already started **so that** I do not waste time on an event I cannot join.
Priority: TBD · Source: FR-12 · Size: TBD

```gherkin
Scenario: One minute before the start
  Given the event "Arduino 101" starts 2026-12-18 at 14:00
  And the current time is 2026-12-18 13:59
  When student 2025001 registers
  Then the Registration status is Registered

Scenario: One minute after the start
  Given the event "Arduino 101" starts 2026-12-18 at 14:00
  And the current time is 2026-12-18 14:01
  When student 2025001 registers
  Then the registration is rejected with "Event has already started"
  And no Registration is created
```

### US-09 · Respect the event capacity
**As a** club leader **I want** the capacity of my event to be a hard limit **so that** the room never overflows.
Priority: TBD · Source: FR-13 · Size: TBD

```gherkin
Scenario: Last free place
  Given the event "Arduino 101" has capacity 30 and 29 registered
  When student 2025001 registers
  Then the Registration status is Registered
  And the event shows 0 places left

Scenario: Event is full
  Given the event "Arduino 101" has capacity 30 and 30 registered
  When student 2025002 registers
  Then the registration is rejected with "Event is full"
  And the number of registered students stays 30

Scenario: Two students request the last place at the same time
  Given the event "Arduino 101" has capacity 30 and 29 registered
  When students 2025001 and 2025002 register at the same moment
  Then exactly one of them has status Registered
  And the other is rejected with "Event is full"
  And the number of registered students is 30
```

### US-10 · Cancel a registration up to 24 hours before the start
**As a** student **I want** to cancel my registration while at least 24 hours remain **so that** my place is free for someone else and the organiser can rely on the attendance numbers.
Priority: TBD · Source: FR-17, FR-18, FR-19 · Size: TBD

```gherkin
Scenario: Cancel exactly 24 hours before the start
  Given student 2025001 has a Registered registration for "Arduino 101"
  And the event starts 2026-12-18 at 14:00
  And the current time is 2026-12-17 14:00
  When student 2025001 cancels the registration
  Then the Registration status is Cancelled
  And the number of registered students decreases by 1

Scenario: Cancelled place is released
  Given the event "Arduino 101" has capacity 30 and 30 registered, including student 2025001
  And the event starts in 3 days
  When student 2025001 cancels the registration
  And student 2025002 registers
  Then the Registration status of student 2025002 is Registered
  And the number of registered students is 30

Scenario: One minute too late
  Given student 2025001 has a Registered registration for "Arduino 101"
  And the event starts 2026-12-18 at 14:00
  And the current time is 2026-12-17 14:01
  When student 2025001 cancels the registration
  Then the cancellation is rejected with "Cancellation closed 24 hours before the start"
  And the Registration status stays Registered

Scenario: One hour before the start
  Given student 2025001 has a Registered registration for "Arduino 101"
  And the current time is 2026-12-18 13:00
  When student 2025001 cancels the registration
  Then the cancellation is rejected with "Cancellation closed 24 hours before the start"
  And the number of registered students is unchanged
```

### US-11 · Receive a reminder
**As a** student **I want** a reminder before an event I registered for **so that** I do not forget to come.
Priority: Should · Source: FR-24 · Size: TBD

```gherkin
Scenario: Reminder for an active registration
  Given student 2025001 has a Registered registration for "Arduino 101"
  And the event starts 2026-12-18 at 14:00
  And the assumed reminder lead time is 24 hours (srs.md Section 5.1)
  When the time reaches 2026-12-17 14:00
  Then student 2025001 receives a reminder naming "Arduino 101", 2026-12-18 and 14:00

Scenario: No reminder after cancelling
  Given student 2025001 has a Cancelled registration for "Arduino 101"
  When the time reaches 2026-12-17 14:00
  Then student 2025001 receives 0 reminders for "Arduino 101"
```
### US-12 · Check in a student at the door
**As an** organiser **I want** to check in a student with their ticket ID **so that** the queue is short and I know who really came.
Priority: Must · Source: FR-15, FR-16 · Size: TBD

```gherkin
Scenario: Registered student with a valid ticket
  Given student 2025001 has a Registered registration for "Arduino 101" with ticket ID T1
  When I check in ticket T1 for "Arduino 101"
  Then the Registration status is CheckedIn
  And the message "Checked in" is shown with the student's name

Scenario: Ticket of another event
  Given ticket T2 belongs to the event "Hackathon kickoff"
  When I check in ticket T2 for "Arduino 101"
  Then the check-in is rejected with "Ticket not valid for this event"
  And no Registration status changes

Scenario: Cancelled registration
  Given the registration with ticket T3 has status Cancelled
  When I check in ticket T3 for "Arduino 101"
  Then the check-in is rejected with "Registration is not active"

Scenario: Already checked in
  Given the registration with ticket T1 has status CheckedIn
  When I check in ticket T1 again
  Then the check-in is rejected with "Already checked in"
  And the number of checked-in students does not change

Scenario: Checked-in count reaches the capacity
  Given the event "Arduino 101" has capacity 30 and 30 students already have status CheckedIn due to a manual file edit or capacity reduction
  When I check in a 31st student with a Registered ticket T31
  Then the check-in is refused with "Event is at capacity"
```

### US-13 · See who registered
**As an** organiser **I want** to see the name, student ID, email and phone number of every student registered for my event **so that** I can prepare badges and call students who do not show up.
Priority: TBD · Source: FR-22, NFR-05 · Size: TBD

```gherkin
Scenario: List for my own event
  Given I organise "Arduino 101" with 13 registered students
  When I open the registration list of "Arduino 101"
  Then the list shows 13 rows
  And each row shows name, student ID, email and phone number

Scenario: Event of another club
  Given "Hackathon kickoff" is organised by someone else
  When I open the registration list of "Hackathon kickoff"
  Then access is denied with "You do not manage this event"
  And no personal data is shown
```

### US-14 · See attendance per event
**As an** organiser **I want** to see how many registered students really came **so that** the club knows the real turnout.
Priority: TBD · Source: FR-25 · Size: TBD

```gherkin
Scenario: Partial attendance
  Given the event "Arduino 101" has 30 registered students and 24 with status CheckedIn
  When I open the attendance of "Arduino 101"
  Then the page shows "24 of 30 checked in"

Scenario: Nobody checked in yet
  Given the event "Arduino 101" has 30 registered students and 0 with status CheckedIn
  When I open the attendance of "Arduino 101"
  Then the page shows "0 of 30 checked in"
```

### US-15 · See the monthly activity report
**As an** administrator **I want** a monthly activity report across all clubs **so that** Student Affairs can see which clubs are active.
Priority: TBD · Source: FR-23 · Size: TBD

```gherkin
Scenario: Month with activity
  Given in 2026-11 "Robotics Club" had 4 events, 96 registrations and 80 CheckedIn
  And in 2026-11 "IT Club" had 2 events, 40 registrations and 31 CheckedIn
  When I request the report for 2026-11
  Then the report lists both clubs with these figures
  And the totals are 6 events, 136 registrations and 111 CheckedIn

Scenario: Month without activity
  Given no club had an event in 2026-07
  When I request the report for 2026-07
  Then the report shows "No activity in 2026-07"
```

### US-16 · Join the waiting list
**As a** student **I want** to join the waiting list of a full event **so that** I still have a chance to attend.
Priority: TBD · Source: FR-26 · Size: TBD

```gherkin
Scenario: Join the waiting list of a full event
  Given the event "Arduino 101" has capacity 30 and 30 registered
  And student 2025002 has no registration for it
  When student 2025002 joins the waiting list
  Then a Registration with status Waitlisted is created
  And the number of registered students stays 30

Scenario: Event still has free places
  Given the event "Arduino 101" has capacity 30 and 29 registered
  When student 2025002 tries to join the waiting list
  Then the request is rejected with "Places are still available"
  And no Waitlisted registration is created
```

### US-17 · Find my ticket ID
**As a** student **I want** to see my registrations with their ticket IDs **so that** I can show the right ticket at the door.
Priority: TBD · Source: FR-14 · Size: TBD

```gherkin
Scenario: View my active registration
  Given student 2025001 has a Registered registration for "Arduino 101" with ticket ID T1
  When student 2025001 opens "My registrations"
  Then the list shows "Arduino 101" with status Registered and ticket ID T1

Scenario: No registrations
  Given student 2025003 has no registrations
  When student 2025003 opens "My registrations"
  Then the message "You have no registrations" is shown
```

### US-18 · Track the approval status of my events
**As a** club leader **I want** to see the approval status of each event I submitted **so that** I know when students can see it.
Priority: TBD · Source: FR-07, FR-08 · Size: TBD

```gherkin
Scenario: Event waiting for approval
  Given "Robotics Club" submitted "Arduino 101" and it has not been reviewed
  When the club leader opens the club's event list
  Then "Arduino 101" is shown as "Waiting for approval"

Scenario: Rejected event
  Given the administrator rejected "Arduino 101"
  When the club leader opens the club's event list
  Then "Arduino 101" is shown as "Rejected"
  And "Arduino 101" is not in the student event list
```

---

## INVEST check

| INVEST | US-06 · Register for an event and get a ticket ID |
|---|---|
| Independent | Needs a published event (US-04), but can be built and demonstrated with test data. |
| Negotiable | How the phone number is entered and what the ticket ID looks like are open; the rule "phone number required" (C1) is not. |
| Valuable | Replaces the paper sign-up and gives each student a place and an ID for the door (N-02, N-04, N-15). |
| Estimable | Rules and data fields are clear; the team sizes it in planning poker in Task 5. |
| Small | Fits in one sprint; the duplicate, past-event and capacity rules (US-07 to US-09) are separate stories. |
| Testable | Three scenarios with concrete counts and messages: registered with ticket ID, phone missing, unique ticket IDs. |

| INVEST | US-10 · Cancel a registration up to 24 hours before the start |
|---|---|
| Independent | Needs a registration (US-06), but can be tested with prepared registrations. |
| Negotiable | How the student finds the registration is open; the 24-hour limit (C2) is not. |
| Valuable | Frees places for others and keeps the attendance estimate reliable (N-06). |
| Estimable | One status change, one count change and one time check; the team can size it after agreeing on the time source for tests. |
| Small | Fits in one sprint; flagging late cancellers is deferred (see below). If it grows past 8 points, split the rejection scenarios into their own story. |
| Testable | Both sides of the boundary: starts 2026-12-18 14:00, cancel at 2026-12-17 14:00 succeeds, at 14:01 it is rejected. |

| INVEST | US-12 · Check in a student at the door |
|---|---|
| Independent | Needs registrations and ticket IDs (US-06) but can be built with test data. |
| Negotiable | Card scan or typed ID is open for the CLI; "only active registrations of this event" is not. |
| Valuable | Replaces paper lists at the door and feeds the attendance count (N-05). |
| Estimable | Five clear outcomes; the team can size it after choosing typed ticket IDs for the CLI. |
| Small | Fits in one sprint; attendance display is US-14. If it grows past 8 points, split the capacity rule into its own story. |
| Testable | Five scenarios: valid, other event, cancelled, already checked in, capacity reached. |

---

## Deferred stories

These stories were cut from release 1. Their requirements stay in `requirements.md` and become `gap` rows in `traceability.csv` (Task 5).

| Cut story | Requirement ids | Reason |
|---|---|---|
| Join the waiting list | FR-26 | Should feature in the brief; UC-02 flow 4a still describes it. |
| Review cancellation violations (club leader) | FR-20 | The violation rule is not defined by the client yet. |
| View student details (administrator) | FR-21, NFR-07 | The administrator field list is not defined yet. |

## Open points found while writing the stories

1. **Behaviour without an FR yet:** duplicate club name (US-01), "already checked in" and "registration is not active" at check-in (US-12). Add FRs in `srs.md` or remove the scenarios.
2. **FR-16 and FR-13:** with capacity as a hard limit, the checked-in count can only reach the capacity if every place is used; the scenario in US-12 covers that edge. Confirm that FR-16 is needed, or merge it into FR-15.
3. **Reminder lead time (FR-24)** is not decided. US-11 assumes 24 hours; confirm with the client.
4. **Report contents (FR-23)** are assumed to be events, registrations and CheckedIn per club and in total (US-15).
5. **Ticket ID format (FR-14)** is not defined; the scenarios only require that it exists and is unique.
6. **Message texts** are proposals; align them with the CLI in Lab-06.