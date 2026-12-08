# Reuse Inventory · ITC Club Hub Core

**Team:** longblackcoffee · **Version:** 1.0 · **Date:** 2026-12-08 · **Task:** Lab-04 Task 5  
**Repository licence (Lab-03):** MIT

## Make-or-Reuse Table

| Need | Options Considered | Decision | Reason | Licence | Pinned Version | Maintained? (Last Release) |
|---|---|---|---|---|---|---|
| **Unit testing** | GoogleTest, Catch2, doctest | **Reuse** | Industry standard with first-class CMake/CTest integration; already used for our Lab-03 domain tests. | BSD-3-Clause | `v1.17.0` | Active (`v1.17.0` on 2025-04-30; latest `v1.18.0` on 2026-08-10) |
| **File storage (CSV)** | `rapidcsv`, `fast-cpp-csv-parser`, custom parser | **Reuse** | Lab-02 chose CSV storage. Our custom `event_csv.cpp` splits on raw commas and breaks on quoted titles; `rapidcsv` is header-only and reads columns by header name. | BSD-3-Clause | `v9.09` | Active (`v9.09` released 2026-11-21) |
| **Date & time (24-hour rule)** | `std::chrono` (C++20), Howard Hinnant `date` | **Reuse (std)** | Built into C++20 (`sys_seconds`, `24h`), giving type-safe duration math with zero external dependencies. | n/a (C++20 stdlib) | C++20 | Maintained by compiler/stdlib vendors |
| **CLI input handling** | `std::cin` / `std::getline`, CLI11 | **Build** | A simple interactive menu and a few flags need minimal parsing; writing it avoids extra dependency overhead. | MIT (ours) | n/a | n/a |
| **Registration rules** | None (domain-specific) | **Build** | Core graded business logic (capacity, no duplicates, 24 h cancellation, past-event check, approved clubs) is unique to Club Hub. | MIT (ours) | n/a | n/a |
| **Reminders** | OS task schedulers, timer libraries | **Defer** | Out of scope for Sprint 1 core CLI; will be scoped and scheduled in Sprint 2 if capacity allows. | n/a | n/a | n/a |
| **Monthly report** | `std::format`, `fmt`, custom formatter | **Build** | Plain-text and CSV aggregate summaries can be generated directly from loaded records using standard C++20 I/O. | MIT (ours) | n/a | n/a |
| **Logging** | `spdlog`, `std::clog` | **Defer** | Standard `std::clog` with our `Student::redacted()` helper is sufficient for now; `spdlog` is our candidate if structured file logging is needed later. | n/a | n/a | n/a |

## Licence Compatibility Check

**Repository licence (Lab-03):** MIT

| Library | Pinned Version | Licence | Compatible with MIT? | Required Obligations |
|---|---|---|---|---|
| **GoogleTest** | `v1.17.0` | BSD-3-Clause | **Yes** | Keep copyright notice and licence text in `licenses/googletest-LICENSE.txt` and list it in `THIRD_PARTY_NOTICES.md`. Used for tests only (not shipped). |
| **rapidcsv** | `v9.09` | BSD-3-Clause | **Yes** | Keep copyright notice and licence text in `licenses/rapidcsv-LICENSE.txt` and list it in `THIRD_PARTY_NOTICES.md`. Because it is header-only, include the notice with any distributed binary. |

* **Why BSD-3-Clause is compatible with MIT:** Both are permissive licences. BSD-3-Clause allows us to use, modify, and redistribute the libraries inside our MIT-licensed repository as long as we preserve their copyright notices and licence texts and do not use the authors' names to endorse Club Hub.
* **What a GPL library would require:** Linking a strong copyleft (GPL-3.0) library into Club Hub would make the combined program a derivative work. We would be required to distribute the entire combined application under GPL-3.0 and provide its full source code, preventing us (and future student teams) from keeping the combined work under MIT. For that reason, we restrict dependencies to permissive licences (MIT / BSD-3-Clause).

## Verification

**Environment:** Windows · Visual Studio 18 2026 generator · MSVC `19.51.36260.0` · CMake `4.5.0-rc1` · Verified on 2026-12-08.

**Clean build and test command:**
```bash
rm -rf build
cmake -S . -B build && cmake --build build && ctest --test-dir build -C Debug --output-on-failure
```

**CTest summary:**
```text
14/14 Test #14: CsvSmokeTest.ReadsEventTitlesAndCapacities ..........   Passed    0.02 sec

100% tests passed, 0 tests failed out of 14

Total Test time (real) =   0.24 sec
```

All 14 tests passed: 13 existing domain/privacy/CLI tests plus `CsvSmokeTest.ReadsEventTitlesAndCapacities`, confirming that `rapidcsv v9.09` and `googletest v1.17.0` fetch, build, link, and parse `tests/data/events.csv` cleanly.