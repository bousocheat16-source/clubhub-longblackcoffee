# Use Case Notes · ITC Club Hub
Version 1.0 · 2026-12-29 · Team longblackcoffee

## Actors
- **Student:** Browses, filters, registers for, and cancels event registrations; manages optional personal data.
- **Organiser:** Checks registered students in at the door and views live attendance counts.
- **Club Leader:** Registers a club, publishes events once approved, and views aggregated faculty/year stats.
- **Administrator:** Approves or rejects pending clubs, generates monthly activity reports, persists CSV data, and runs data purge.
- **Email Service (secondary):** Sends registration confirmations and 24-hour event reminders.

## Relationships
- **«include» Register for event / Check in student → Identify student:** Both "Register for event" (`US-02`) and "Check in student" (`US-07`) always look up and verify the student by student ID before reserving or marking a seat. Extracting "Identify student" (`UC6`) keeps those shared validation steps defined once and avoids duplicating them across two flows.
- **«extend» Join waiting list → Register for event:** Only when an event has reached full capacity (`FR-06`) does the student receive the optional waiting-list offer (`US-10`, Should). Normal registrations do not execute this path, so modelling it as an extension keeps the base "Register for event" (`UC3`) flow clean and focused on the standard booking path.

## Use case to story

| Use case | Actor(s) | Stories |
|---|---|---|
| Browse events | Student | US-01 |
| Filter events | Student | US-13 |
| Register for event | Student, Email Service | US-02 |
| Join waiting list | Student | US-10 |
| Cancel registration | Student | US-03 |
| Identify student | Student, Organiser (included) | US-02, US-07 |
| Check in student | Organiser | US-07, US-12 |
| Register club | Club Leader | US-05 |
| Approve or reject club | Administrator | US-06 |
| Publish event | Club Leader | US-04 |
| Generate monthly report | Administrator, Club Leader | US-09, US-14 |
| Send event reminder | Email Service | US-11 |
| Persist and purge data | Administrator, Student | US-08, US-15 |