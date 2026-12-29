# Registration State Transition Table

Matches the **Registration life cycle** state machine cell by cell.
Initial transitions (on creation): `[*] --register [seat free]--> Registered`, `[*] --register [event full]--> Waitlisted`.
Final states: `Cancelled --> [*]`, `CheckedIn --> [*]`.

| State | `seatFreed` | `cancel` | `checkIn` |
| :--- | :--- | :--- | :--- |
| `Registered` | illegal | `Cancelled` (guard: `start - now >= 24 h`) | `CheckedIn` |
| `Waitlisted` | `Registered` | `Cancelled` (guard: `start - now >= 24 h`) | illegal |
| `Cancelled` | illegal | illegal | illegal |
| `CheckedIn` | illegal | illegal | illegal |
