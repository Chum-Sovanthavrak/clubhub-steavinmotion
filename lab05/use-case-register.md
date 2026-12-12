# Use case register · ITC Club Hub
Version 0.1 · 2026-12-13 · Team SteavInMotion

| Id | Use case | Status |
|---|---|---|
| UC-02 | Register for an event | Written (this file) |

# UC-02 · Register for an event

Primary actor: Student · Level: user goal

Stakeholders and interests:
- **Student:** gets a place quickly, receives a ticket ID, shares only the data that is needed.
- **Organiser:** has an accurate list of students with name, student ID, email and phone number to prepare badges and contact absent students.
- **Club leader:** wants the event filled without exceeding the room capacity.
- **Administrator (Student Affairs Office):** wants the business rules (capacity, one registration per student, no past events) enforced every time.

Precondition: The student is identified by their student ID. The event is published, meaning its club is Approved and the administrator approved the event.

Trigger: The student selects an event in the event list and chooses Register.

## Main success scenario
1. The student selects an event and chooses Register.
2. The system checks that the event starts in the future.
3. The system checks that the student has no active registration for this event.
4. The system checks that a place is free (registered students < capacity).
5. The system checks that the student has provided a phone number.
6. The system creates a Registration with status Registered and issues a unique ticket ID.
7. The system confirms the registration and shows the ticket ID and the event details.

## Alternative flows
2a. The event is in the past (its start time has passed):
  1. The system rejects the registration with "Event has already started".
  2. No Registration is created. The use case ends.

3a. The student is already registered (an active Registration exists):
  1. The system rejects the registration with "Already registered".
  2. The system shows the existing Registration. The use case ends.

4a. The event is full (registered students = capacity), including when another student took the last place a moment earlier (the waiting list offer is a Should feature):
  1. The system rejects the registration with "Event is full" and offers the waiting list.
  2. If the student accepts, the system creates a Registration with status Waitlisted and the use case ends.
  3. If the student declines, no Registration is created and the use case ends.

5a. The student has not provided a phone number:
  1. The system asks for the phone number.
  2. If the student provides it, the use case continues at step 6.
  3. If the student does not, the system rejects the registration with "Phone number is required" and the use case ends.

6a. Saving fails (for example a crash while writing the data):
  1. The system keeps all previously confirmed registrations unchanged (NFR-03).
  2. After restart the system shows that the new registration was not saved and the student can try again. The use case ends.

## Postcondition
- **Success:** a Registration with status Registered exists for the student and the event, one place is used, and the student holds a unique ticket ID.
- **Failure:** no new Registration with status Registered exists and the number of registered students is unchanged. Only alternative flow 4a (accepted) leaves a Registration, with status Waitlisted.

## Traceability
- Main flow: FR-09, FR-14 (story US-06).
- 2a: FR-12 (US-08) · 3a: FR-11 (US-07) · 4a: FR-13 (US-09); the waiting list offer is FR-26 (Should, story deferred) · 5a: FR-10 (US-06) · 6a: NFR-03 (checked in the SRS, no story scenario).

```mermaid
flowchart TD
  A([Student selects Register]) --> B{Event in the future?}
  B -- No --> X1[Reject: event has already started] --> Z([End: no Registration])
  B -- Yes --> C{Already registered?}
  C -- Yes --> X2[Reject: already registered] --> Z
  C -- No --> D{Place available?}
  D -- No --> W{Student joins waiting list?}
  W -- Yes --> W1[Create Registration Waitlisted] --> ZW([End: Waitlisted])
  W -- No --> Z
  D -- Yes --> E{Phone number provided?}
  E -- No --> X3[Reject: phone number is required] --> Z
  E -- Yes --> F[Create Registration Registered and issue ticket ID]
  F --> G{Saved successfully?}
  G -- No --> X4[Show error and keep earlier registrations] --> Z
  G -- Yes --> H[Show confirmation with ticket ID] --> I([End: Registered])
```