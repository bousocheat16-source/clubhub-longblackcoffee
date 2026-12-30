# Registration State Transition Table

Matches the **Registration life cycle** state machine cell by cell.
Initial transitions (on creation): `[*] --register [seat free]--> Registered`, `[*] --register [event full]--> Waitlisted`.
Final states: `Cancelled --> [*]`, `CheckedIn --> [*]`.

| State | `seatFreed` | `cancel` | `checkIn` | Tested by |
| :--- | :--- | :--- | :--- | :--- |
| `Registered` | illegal | `Cancelled` (guard: `start - now >= 24 h`) | `CheckedIn` | `RegistrationRules.RegisteredCanBeCancelled`, `RegistrationRules.RegisteredCanCheckIn`, `Registration.CancelLessThan24hBeforeStartThrows` |
| `Waitlisted` | `Registered` | `Cancelled` (guard: `start - now >= 24 h`) | illegal | `RegistrationRules.WaitlistedBecomesRegisteredWhenSeatFreed`, `RegistrationRules.WaitlistedCanBeCancelled`, `RegistrationRules.WaitlistedCannotCheckIn`, `Registration.CancelLessThan24hBeforeStartThrows` |
| `Cancelled` | illegal | illegal | illegal | `RegistrationRules.CancelledCannotCheckIn` |
| `CheckedIn` | illegal | illegal | illegal | `RegistrationRules.CheckedInCannotBeCancelled` |
