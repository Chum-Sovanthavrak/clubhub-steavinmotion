# Lab-06 · Task 1 · Use case notes

Team SteavInMotion · Diagram: "Club Hub use cases" (version Lab-06 v1.0)
Source: lab05/user-stories.md (version 0.3, US-01 to US-18)

## Actors

| Actor         | Type      | Role in ITC Club Hub                                    |
|---------------|-----------|---------------------------------------------------------|
| Student       | Primary   | Browses events, registers, cancels, finds ticket ID     |
| Organiser     | Primary   | Checks students in at the door, sees registrations and attendance |
| Club Leader   | Primary   | Registers a club and submits events                     |
| Administrator | Primary   | Approves clubs and events, sees the monthly report      |
| Email Service | Secondary | External system that delivers reminders                 |

## Relationships

- «include» Register for event → Identify student: registering always
  starts by identifying the student by student ID (US-06, US-07). The
  other use cases that act on a student's registration, such as Cancel
  registration (US-10) and Check in student (US-12), start with the same
  identification step, so these steps are written once in "Identify
  student" and not repeated. The step is always executed, which is why
  it is an include and not an extend. The lab allows exactly one include,
  so only the base use case Register for event is drawn.

- «extend» Join waiting list → Register for event: this behaviour
  happens only under a condition. When the event is full (BR-01, US-09),
  the student is offered the waiting list instead of only a rejection
  (US-16). A normal registration works without it, so it is optional
  behaviour added to the base use case. US-16 is a Should story that is
  deferred from release 1, but the use case stays in the model.

## Use case to story

| Use case                          | Actor(s)                | Stories                    |
|-----------------------------------|-------------------------|----------------------------|
| Browse events                     | Student                 | US-05                      |
| Register for event                | Student                 | US-06, US-07, US-08, US-09 |
| Identify student                  | (included)              | US-06, US-07               |
| Join waiting list                 | Student (extends)       | US-16                      |
| Cancel registration               | Student                 | US-10                      |
| Find ticket ID                    | Student                 | US-17                      |
| Send reminder                     | Email Service, Student  | US-11                      |
| Check in student                  | Organiser               | US-12                      |
| View registrations and attendance | Organiser               | US-13, US-14               |
| Register club                     | Club Leader             | US-01                      |
| Submit event                      | Club Leader             | US-03                      |
| Approve club                      | Administrator           | US-02                      |
| Approve event                     | Administrator           | US-04                      |
| View monthly report               | Administrator           | US-15                      |

## Coverage

- All Must stories (US-01 to US-10 and US-12) appear in at least one row.
- Should stories US-11, US-13, US-14, US-16 and US-17 are covered.
- US-18 (Track the approval status of my events, Could) is not modelled
  as a separate use case. It is a Could story and is left out to keep the
  diagram within 10 to 14 use cases.