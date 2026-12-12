### US-03 · Register a club
**As a** club leader **I want** to register my club
**so that** it can publish events once it is approved.
Priority: TBD · Source: FR-10 · Size: TBD

```gherkin
Scenario: New club is pending
  Given no club named "Robotics Club" exists
  When I register "Robotics Club" with a description and my student ID
  Then the club status is Pending
  And the administrator sees it in the list of clubs to approve

Scenario: Duplicate club name
  Given a club named "Robotics Club" exists
  When I register "Robotics Club"
  Then the registration is rejected with "Club name already used"
```