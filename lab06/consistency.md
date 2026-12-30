# Class Diagram ↔ C++ Consistency Check · ITC Club Hub
Version 1.1 · 2026-12-30 · Team longblackcoffee

## Diagram → Code and Code → Diagram

| Diagram element | C++ | ✓ |
|---|---|---|
| `class Club` | `include/clubhub/club.hpp` (`clubhub::Club`) | ✓ |
| `Club` `-id: int` | `Club::id_` (`id()`) | ✓ |
| `Club` `-name: string` | `Club::name_` (`name()`) | ✓ |
| `Club` `-description: string` | `Club::description_` (`description()`) | ✓ |
| `Club` `-status: ClubStatus` | `Club::status_` (`status()`) | ✓ |
| `Club` `+approve(): void` | `Club::approve()` in `src/club.cpp` | ✓ |
| `Club` `+publish(e: Event): void` | `Club::publish(const Event&)` in `src/club.cpp` | ✓ |
| `ClubStatus::Pending`, `Approved`, `Rejected` | `enum class ClubStatus` in `club.hpp` | ✓ |
| `Club "1" *-- "0..*" Event` | `Club::events_` (`std::vector<Event>`) | ✓ |
| `Club` `-category: string` | `Club::category_` (`category()`) | ✓ |
| `Club` `+reject(): void` | `Club::reject()` in `src/club.cpp` | ✓ |
| `class Event` | `include/clubhub/event.hpp` (`clubhub::Event`) | ✓ |
| `Event` `-id: int` | `Event::id_` (`id()`) | ✓ |
| `Event` `-title: string` | `Event::title_` (`title()`) | ✓ |
| `Event` `-start: sys_seconds` | `Event::start_` (`TimePoint = std::chrono::sys_seconds`) | ✓ |
| `Event` `-location: string` | `Event::location_` (`location()`) | ✓ |
| `Event` `-capacity: int` | `Event::capacity_` (`capacity()`) | ✓ |
| `Event` `-description: string` | `Event::description_` (`description()`) | ✓ |
| `Event` `+isInPast(now: sys_seconds): bool` | `Event::isInPast(TimePoint)` | ✓ |
| `class Student` | `include/clubhub/student.hpp` (`clubhub::Student`) | ✓ |
| `Student` `-studentId: string` | `Student::id_` (`id()`) | ✓ |
| `Student` `-name: string` | `Student::name_` (`name()`) | ✓ |
| `Student` `-email: string` | `Student::email_` (`email()`) | ✓ |
| `Student` `-phone: string [0..1]` | `Student::phone_` (`std::optional<std::string>`) | ✓ |
| `Student` `-facultyAndYear: string [0..1]` | `Student::facultyAndYear_` (`std::optional<std::string>`) | ✓ |
| `Student` `-remindByEmail: bool` | `Student::remindByEmail_` (`remindersByEmail()`) | ✓ |
| (code only) `giveSmsConsent()`, `withdrawSmsConsent()`, `setEmailReminders()`, `setFacultyAndYear()`, `clearFacultyAndYear()`, `redacted()` | `src/Student.cpp` | ✓ |
| `class Registration` | `include/clubhub/registration.hpp` (`clubhub::Registration`) | ✓ |
| `Registration` `-id: int` | `Registration::id_` (`id()`) | ✓ |
| `Event "1" -- "0..*" Registration` | `Registration::eventId_` (`int`; many side handled by repository) | ✓ |
| `Student "0..*" -- "0..*" Club` | Not implemented yet, planned for a later sprint | ✗ |
| `Student "1" -- "0..*" Registration` | `Registration::studentId_` (`std::string`; many side handled by repository) | ✓ |
| `Registration` `-status: RegistrationStatus` | `Registration::status_` (`status()`) | ✓ |
| `Registration` `-registeredAt: sys_seconds` | `Registration::registeredAt_` (`registeredAt()`) | ✓ |
| `Registration` `+cancel(now, eventStart): void` | `Registration::cancel(...)` in `src/registration.cpp` | ✓ |
| `Registration` `+checkIn(): void` | `Registration::checkIn()` in `src/registration.cpp` | ✓ |
| `RegistrationStatus::Registered`, `Cancelled`, `CheckedIn`, `Waitlisted` | `enum class RegistrationStatus` in `registration.hpp` | ✓ |
| (code only) `RegistrationError` | Exception type for BR-01..BR-05; utility exception omitted from domain diagram | ✓ |
| (code only) `parseTimePoint`, `formatTimePoint`, `maskId` | Free helper functions outside domain entity state | ✓ |

## Differences from Generated C++ Skeleton (`gicitc.com` Export → C++ code…)

1. **Associations as IDs instead of raw pointers:** The generated skeleton represents associations (`Registration -- Event`, `Registration -- Student`) as raw pointers or vectors of pointers. Our headers store `int eventId_` and `std::string studentId_` because records are loaded from separate CSV files and pointers would dangle after a reload.
2. **Optional `[0..1]` attributes, namespace, and time types:** The skeleton omits `[0..1]` fields like `phone` under *Left out of the code*, does not wrap classes in `namespace clubhub`, and lacks `std::chrono::sys_seconds`. Our headers map `[0..1]` to `std::optional<std::string>`, place all symbols in `namespace clubhub`, and use `std::chrono::sys_seconds` for type-safe timestamps.
