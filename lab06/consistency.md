# Lab 06 — UML to C++ Consistency Check

| Class / Element | UML / Specification | C++ Header Mapping | Status |
| :--- | :--- | :--- | :--- |
| **`ClubStatus`** | Enumeration (`Pending`, `Approved`, `Rejected`) | `include/clubhub/club.hpp` — `enum class ClubStatus { Pending, Approved, Rejected };` | Matches |
| **`Club`** | `-` attributes with `const` getters | `include/clubhub/club.hpp` — `id_`, `name_`, `description_`, `status_` (private, trailing `_`) with `const` getters `id()`, `name()`, `description()`, `status()` | Matches |
| **`Club`** | `+` operations (`approve`, `publish`) | `include/clubhub/club.hpp` — `public`: `Club(..., ClubStatus status = ClubStatus::Pending)`, `void approve()`, `void publish(const Event& e)` | Matches |
| **`Club` ↔ `Event`** | Composition (`1 *-- 0..*`), no raw pointers | `include/clubhub/club.hpp` — `std::vector<Event> events_;` with `const std::vector<Event>& events() const` | Matches |
| **`Event`** | `-` attributes with `const` getters | `include/clubhub/event.hpp` — `id_`, `title_`, `start_`, `location_`, `capacity_`, `description_` (private, trailing `_`) with `const noexcept` getters | Matches |
| **`Event`** | Time represented as `sys_seconds` | `include/clubhub/event.hpp` — `using TimePoint = std::chrono::sys_seconds;` used for `start_` and `isInPast(TimePoint now)` | Matches |
| **`Event`** | `+` operations (`isInPast`) | `include/clubhub/event.hpp` — `bool isInPast(TimePoint now) const noexcept`, plus `parseTimePoint` / `formatTimePoint` | Matches |
| **`RegistrationStatus`** | Enumeration (`Registered`, `Cancelled`, `CheckedIn`, `Waitlisted`) | `include/clubhub/registration.hpp` — `enum class RegistrationStatus` | Matches |
| **`Registration`** | `-` attributes with `const` getters | `include/clubhub/registration.hpp` — `id_`, `eventId_`, `studentId_`, `status_`, `registeredAt_` (private, trailing `_`) with `const` getters | Matches |
| **`Registration`** | Associations stored as IDs (no owning pointers) | `include/clubhub/registration.hpp` — `int eventId_;`, `std::string studentId_;` | Matches |
| **`Registration`** | Time represented as `sys_seconds` | `include/clubhub/registration.hpp` — `std::chrono::sys_seconds` used for `registeredAt_`, constructor, `cancel(...)`, and getter | Matches |
| **`Registration`** | `+` operations (`cancel`, `checkIn`) | `include/clubhub/registration.hpp` — `void cancel(...)`, `void checkIn()`, and `RegistrationError : public std::runtime_error` | Matches |
| **`Student`** | `-` attributes, `0..1` optional `phone` | `include/clubhub/student.hpp` — `studentId_`, `name_`, `email_`, `std::optional<std::string> phone_;` with `const` getters | Pending verification |
