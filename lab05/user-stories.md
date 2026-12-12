# User stories · ITC Club Hub
Version 0.1 · 2026-12-13 · Team SteavInMotion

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
Priority: TBD · Source: FR-04 · Size: TBD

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