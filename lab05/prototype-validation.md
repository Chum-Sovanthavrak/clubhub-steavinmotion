# Prototype validation · ITC Club Hub
Version 0.1 · 2026-12-13 · Team SteavInMotion

## Participants
| User | Not in our team | Role played | Date | Observer | Notes |
|------|-----------------|-------------|------|----------|-------|
| U1 | yes | student | 2026-12-13 | Ty Vannavuth | ITC student, never used Club Hub |
| U2 | yes | student | 2026-12-13 | Ty Vannavuth | RUPP student, never used Club Hub |

## Setup for the observer
- Show the prototype on a laptop or phone. Say: "Today is Thursday 14 January 2027, 10:00. You are a student called Sok."
- Say: "We test the prototype, not you. There are no wrong answers."
- Do not help during a task. Write down where the user hesitates, that is the data.
- Stop a task after 3 minutes and mark it "not finished".

## Think-aloud instructions (read to the user)
"Please say out loud what you are looking at, what you are thinking and what you expect to happen when you click. Say it even if it seems obvious or silly. If you are unsure, say what you would try first."

## Tasks
| Task | Wording for the user | Success when |
|------|----------------------|--------------|
| T1 | You want to join the Arduino 101 event on Friday. Register for it. | The user reaches the confirmation and can say their ticket ID (US-06, FR-09, FR-14). |
| T2 | You also want to go to the Hackathon kickoff. Try to register for it. | The user finds out the event is full and says what they can do (waiting list, US-16, FR-13, FR-26). |
| T3 | Something came up and you cannot go to Arduino 101 any more. Cancel your registration. | The user reaches "Registration cancelled" (US-10, FR-18, FR-19). |

## What the observer records
For each task: start and stop time, time in seconds, where the user hesitated or went back, what the user said (in quotes), mistakes, whether help was needed (it should be none).
After the tasks, ask: "What was confusing?" and "What information was missing?"

## Observation sheet
| Task | User | Time (s) | Finished? | Hesitations and mistakes | Quotes |
|------|------|----------|-----------|--------------------------|--------|
| T1 | U1 | 120 |yes |stayed on the form screen for 40 s, did not click Confirm registration | "what do i do next?"|
| T2 | U1 | 30| yes |keep clicking back to check other events |"what is this for?" |
| T3 | U1 |10 |yes | | "is that all?"|
| T1 | U2 | 20| no (give up) |tried to put his actual email | "i forgot my email"|
| T2 | U2 | 40|yes | | |
| T3 | U2 |10 |yes | |"ok, what next?" |

## Findings

| # | Finding | User | Severity | Affects (FR, NFR or US id from traceability.csv) | Action |
|---|---------|------|----------|--------------------------------|--------|
| F1 | U2 gave up registering after 20 s because they could not remember their email ("i forgot my email") | U2 | Major | US-06, FR-09 | CR-001: fill in student ID, name and email from stored details (new FR-27) |
| F2 | Neither user registered within the 30 s target: U1 needed 120 s and U2 gave up at 20 s | U1, U2 | Major | NFR-02, US-06 | CR-001 (same fix as F1); time T1 again after the change |
| F3 | After cancelling, both users asked what happens next ("is that all?", "ok, what next?") | U1, U2 | Minor | US-10, FR-18 | Design note for Lab-06: show a clear "cancelled" message with next steps |
| F4 | U1 stayed 40 s on the form without clicking Confirm and asked "what do i do next?" | U1 | Minor | US-06 | Design note for Lab-06: make the Confirm button easier to see |

## Things to watch (not results)
- Does the user notice that the phone number is required before pressing Confirm (FR-10, US-06)?
- Does the user look for the cancellation deadline before registering (FR-17, FR-18, US-10)? FR-01 only says events are listed; it does not say the list or the event page shows the places left or the deadline. If users ask for them, that is a candidate change request.
- Does the user understand "0 places left" and the waiting list offer (FR-13, FR-26, US-16)?
- Can the user find "My registrations" and their ticket ID (FR-14, US-17)?
- Does the user understand why one registration cannot be cancelled (FR-17)?
- Compare the time of T1 with NFR-02 of the SRS (first-time student registers without help in under 30 seconds) and write the result in the observation sheet.

## Design notes for Lab-06
## Design notes for Lab-06
- F3: After cancelling a registration, show a clear "Registration cancelled" message with what happens next (for example "One place is free again"). U1 and U2 asked "is that all?" and "ok, what next?".
- F4: Make the "Confirm registration" button easy to find on the form screen. U1 stayed 40 s on the form and asked "what do i do next?".