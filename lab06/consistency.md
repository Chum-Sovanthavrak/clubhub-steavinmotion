# Lab-06 · Task 3 · Diagram and code consistency

## Diagram → code

| Diagram element | C++ | ✓ |
|---|---|---|
| class Club | include/clubhub/club.hpp | ✓ |
| Club -id: int | Club::id_ | ✓ |
| Club -name: string | Club::name_ | ✓ |
| Club -description: string | Club::description_ | ✓ |
| Club -status: ClubStatus | Club::status_ | ✓ |
| Club +approve() | Club::approve | ✓ |
| Club +publish(e: Event) | Club::publish | ✓ |
| class Event | include/clubhub/event.hpp | ✓ |
| Event -id: string | Event::id_ | ✓ |
| Event -title: string | Event::title_ | ✓ |
| Event -start: sys_seconds | Event::start_ (TimePoint = sys_seconds) | ✓ |
| Event -location: string | Event::location_ | ✓ |
| Event -capacity: int | Event::capacity_ | ✓ |
| Event -description: string | Event::description_ | ✓ |
| Event -approved: bool | Event::approved_ | ✓ |
| Event +approve() | Event::approve | ✓ |
| Event +isInPast(now) | Event::isInPast | ✓ |
| class Student | include/clubhub/Student.h | ✓ |
| Student -studentId: string | Student::id_ | ✓ |
| Student -name: string | Student::name_ | ✓ |
| Student -email: string | Student::email_ | ✓ |
| Student -phone: string [0..1] | Student::phone_ (std::optional) | ✓ |
| class Registration | include/clubhub/registration.hpp | ✓ |
| Registration -id: int | Registration::id_ | ✓ |
| Registration -status: RegistrationStatus | Registration::status_ | ✓ |
| Registration -registeredAt: sys_seconds | Registration::registeredAt_ | ✓ |
| Registration +cancel(now, eventStart) | Registration::cancel | ✓ |
| Registration +checkIn() | Registration::checkIn | ✓ |
| Club *-- Event, end Club "1" | the Club that holds the Event | ✓ |
| Club *-- Event, end Event "0..*" | Club::events_ (std::vector<Event>) | ✓ |
| Event -- Registration, end Event "1" | Registration::eventId_ | ✓ |
| Event -- Registration, end Registration "0..*" | repository (Sprint 1), by eventId_ | ✓ |
| Student -- Registration, end Student "1" | Registration::studentId_ | ✓ |
| Student -- Registration, end Registration "0..*" | repository (Sprint 1), by studentId_ | ✓ |
| enumeration ClubStatus | enum class ClubStatus in club.hpp | ✓ |
| ClubStatus::Pending | ClubStatus::Pending | ✓ |
| ClubStatus::Approved | ClubStatus::Approved | ✓ |
| ClubStatus::Rejected | ClubStatus::Rejected | ✓ |
| enumeration RegistrationStatus | enum class RegistrationStatus in registration.hpp | ✓ |
| RegistrationStatus::Registered | RegistrationStatus::Registered | ✓ |
| RegistrationStatus::Cancelled | RegistrationStatus::Cancelled | ✓ |
| RegistrationStatus::CheckedIn | RegistrationStatus::CheckedIn | ✓ |
| RegistrationStatus::Waitlisted | RegistrationStatus::Waitlisted | ✓ |

## Code → diagram

| Code only | Why it is not in the diagram | ✓ |
|---|---|---|
| RegistrationError | exception type, not a domain concept | ✓ |
| Constructors and const getters | follow from the attribute mapping | ✓ |
| Event::hasStarted, parseTimePoint, formatTimePoint | helpers from an earlier lab | ✓ |
| Student::giveSmsConsent, withdrawSmsConsent, redacted, maskId | privacy helpers from an earlier lab | ✓ |

## Generated skeleton compared with our headers

1. The skeleton writes an association as a pointer or a vector of pointers; we store ids.
2. The skeleton lists phone under "Left out of the code"; we use std::optional<std::string>.
