# Lab-06 · Task 5 · Registration state table

| State \ Trigger | seatFreed | cancel | checkIn |
|---|---|---|---|
| Registered | illegal | Cancelled | CheckedIn |
| Waitlisted | Registered | Cancelled | illegal |
| Cancelled | illegal | illegal | illegal |
| CheckedIn | illegal | illegal | illegal |

Both cancel transitions have the guard `start - now >= 24 h` (BR-03).
