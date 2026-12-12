# Interview notes · ITC Club Hub
Version 0.1 · 2026-11-27 · Team SteavInMotion

- **Interview date:** 2026-11-27
- **Team members:** Ty Vannavuth, Keng Kolpanha, Chum Sovanthavrak, Phorst Chan Sereywattana
- **Client (TA):** <TA name> · **Client role(s):** Club president / organiser
- **Lead interviewer (PO):** Phorst Chan Sereywattana
- **Supporting interviewer:** Keng Kolpanha
- **Note-taker:** Ty Vannavuth
- **Time-keeper:** Keng Kolpanha

---

## Interview Goals
1. Understand how events, sign-up, and check-in work day to day, and what goes wrong.
2. Learn the quality expectations: speed, devices, and bad Wi-Fi.
3. Learn what student data clubs need and who should see it.

---

## Questions & Client Responses

### Q1 (Script Q5). How long should it take a student to register for an event?
- **Asked by:** Phorst Chan Sereywattana
- **Client response:** "Fast check-in: 1–3 seconds."
- **Probing / Numbers captured:** Turned *"fast"* into a concrete target of **1–3 seconds** (clarify whether this applies to check-in at the door as well as event registration).

### Q2 (Script Q10). Who should not be able to see students' personal information?
- **Asked by:** Phorst Chan Sereywattana
- **Client response:** "Students and other club owners (admin can)."
- **Notes:** Only the organising club's authorised leaders/organisers and Student Affairs Administrators may view registrants' personal data; regular students and other clubs cannot.

### Q3 (Script Q9). What do you need to know about a student who registers?
- **Asked by:** Phorst Chan Sereywattana
- **Client response:** "Name, ID, email, phone."
- **Notes:** Conflicts with Lab-03 data inventory / case-study brief, where phone number is optional rather than mandatory.

### Q4 (Script Q12). What do you do when a student cannot come?
- **Asked by:** Phorst Chan Sereywattana
- **Client response:** *(No response recorded during session — moved to Open questions below.)*

### Q5 (Script Q13). What do you do when the room is full?
- **Asked by:** Phorst Chan Sereywattana
- **Client response:** *(No response recorded during session — moved to Open questions below.)*

### Q6 (Script Q6). How do you check in the students' attendance?
- **Asked by:** Keng Kolpanha
- **Client response:** "Give ticket ID to students after registration."
- **Notes:** Students receive a unique ticket ID upon registering, which organisers verify at the door for check-in.

### Q7 (Script Q11). How do you handle the cancellation policy?
- **Asked by:** Keng Kolpanha
- **Client response:** "Cancel 24 hours before."
- **Probing / Numbers captured:** Concrete cutoff window of **24 hours** before event start time.

### Q8 (Script Q3). How do you store the data?
- **Asked by:** Keng Kolpanha
- **Client response:** "In the system."
- **Notes:** Centralised storage in Club Hub rather than scattered paper sheets or ad-hoc social media lists (aligns with C++20 CSV/JSON persistence in the project brief).

### Q9 (Script Q13). When can the students be denied entry to the event?
- **Asked by:** Keng Kolpanha
- **Client response:** "Capacity limit."
- **Notes:** Entry is denied once the event's maximum capacity is reached (and if a student is not validly registered).

### Q10 (Script Q4). How many students can attend?
- **Asked by:** Phorst Chan Sereywattana
- **Client response:** "Depends on club owner."
- **Notes:** Event capacity is configurable per event by the club leader/owner when creating or publishing the event.

### Q11 (Script Q11). How to deal with students who break the cancellation policy?
- **Asked by:** Phorst Chan Sereywattana
- **Client response:** "Send info to club leader."
- **Notes:** Late cancellations or policy violations are flagged/reported to the club leader rather than handled automatically with an immediate ban.

### Q12 (Script Q14). What should be done by the first demo?
- **Asked by:** Phorst Chan Sereywattana
- **Client response:** "Create events, register."
- **Notes:** Minimum viable scope for the first demo covers club leaders creating events and students registering for them.

---

## Summary of Top Needs
1. **Core registration & event creation flow:** Club leaders can create events with custom capacities and students can register (priority for the first demo).
2. **Ticket-ID check-in & speed:** Issue a ticket ID on registration to support fast (1–3 second) check-in and enforce room capacity limits.
3. **Privacy & cancellation rules:** Restrict personal data (name, student ID, email, phone) to the owning club and admins; enforce the 24-hour cancellation cutoff and notify the club leader of violations.

---

## Open Questions (Sent to Client)
1. **Unanswered Q4 (No-shows / inability to attend):** When a registered student cannot come and misses the 24-hour cancellation window, how should organisers record or handle their status (e.g., mark as no-show, release the spot at the door)?
   - *Client answer:* `<Pending client reply>`
2. **Unanswered Q5 (Full room / waitlist):** When an event reaches capacity, should students be placed on a waiting list or blocked from registering?
   - *Client answer:* `<Pending client reply>`
3. **Registration vs. check-in speed (Q1 follow-up):** You mentioned "1–3 seconds" for fast check-in—how many seconds is acceptable for a first-time student to complete an event registration?
   - *Client answer:* `<Pending client reply>`
4. **Offline / bad Wi-Fi & devices (Script Q7 & Q8):** Which devices do organisers use at the door, and how should check-in behave if the hall Wi-Fi drops?
   - *Client answer:* `<Pending client reply>`
5. **Mandatory vs. optional phone number (Q3 follow-up):** Should a student's phone number be required at registration or kept optional as in our Lab-03 data inventory?
   - *Client answer:* `<Pending client reply>`