# Conflicts – ITC Club Hub

Version 0.1 | 2026-12-12 | Team SteavInMotion | 

These are the team’s proposed decisions. The Product Owner will record the client’s response and date under each conflict.

## C1 – Should a phone number be mandatory?

**Positions**

- **A. Organiser.** Require a phone number so organisers can call students who do not show up.
- **B. Student representative.** Keep phone numbers optional, as stated in the case study brief, and collect only necessary data.

**Interests**  
Organisers need to reach absent students quickly. Students want control over who can contact them and how their personal data is used.

**Options**

- **A.** Require a phone number for every event registration and restrict organiser access to their own events.
- **B.** Keep phone numbers optional and use the registered email address when no number is available.

**Decision A.** A student must provide a phone number to register. The organiser can see the number on the registration list for their event.

**Rationale**  
A phone call lets the organiser check whether a missing student is still coming when the event is about to start. This choice excludes students who cannot provide a number and changes the brief’s optional phone rule. The client should confirm whether the need for immediate contact justifies that restriction and how long numbers may be kept.

**Requirements created or changed** : UR-11, FR-10 and FR-22. Related privacy controls are UR-08, NFR-04 and NFR-05.  
**Evidence** : N-11 (Q9), N-08 (Q10) and the Lab-05 personal data brief.  
**Agreed by:** Pin Seavmuy (Client)
**Date:** 2026-12-04

## C2 – When should cancellation close?

**Positions**

- **A. Club president.** Allow cancellation until the event starts to encourage sign-ups.
- **B. Organiser.** Close cancellation 48 hours before the event to finalise food orders and print badges.

**Interests**  
Students need flexibility when their plans change. Organisers need a reliable attendance estimate before committing resources.

**Options**

- **A.** Allow cancellation until the event starts.
- **B.** Close cancellation 48 hours before the start.
- **B (modified).** Close cancellation 24 hours before the start.

**Decision B (modified).** A student can cancel when at least 24 hours remain. A successful cancellation frees one place. The system rejects requests made with less than 24 hours remaining.

**Rationale**  
The 24-hour rule matches the brief and the Q11 interview answer. It gives students one more day to change their plans than the 48-hour option. Organisers still have one day to prepare, although orders placed two days ahead may need adjustment.

**Boundary example**  
For an event starting Friday at 2 pm, cancellation succeeds on Thursday at 2 pm. At 2:01 pm on Thursday, the system rejects it and keeps the registration active.

**Requirements created or changed** : UR-06, FR-17 and FR-18. FR-19 controls the release of the place.  
**Evidence** : N-06 (Q11) and the Lab-05 cancellation rule.  
**Agreed by:** Pin Seavmuy (Client)
**Date:** 2026-12-04

## C3 – Who approves an event before publication?

**Positions**

- **A. Administrator.** Review every event before students can see it.
- **B. Club leaders.** Allow approved clubs to publish events on the same day without waiting for another review.

**Interests**  
The administrator wants oversight of each announcement. Club leaders want to avoid delays that leave students too little time to register.

**Options**

- **A.** Require an administrator to approve every event before publication.
- **B.** Let approved clubs publish events directly.

**Decision A.** Only approved clubs may publish events. An administrator must also approve each event individually. Pending and rejected events stay hidden from students.

**Rationale**  
Club approval establishes who may organise events. Reviewing each event gives the administrator a chance to spot problems in a specific announcement before students see it. This can delay publication, so the Product Owner should ask the client how quickly administrators can review submissions.

**Requirements created or changed*S* : FR-07 and FR-08 refine UR-15. The separate club approval rule remains in UR-17, FR-05 and FR-06.  
**Evidence** : Lab-05 conflict C3. N-15 covers event creation and N-17 covers club approval. C3 adds the individual event review.  
**Agreed by:** Pin Seavmuy (Client)
**Date:** 2026-12-04