# Reuse inventory · Club Hub core

Version 0.1 · 2026-12-08 · Lab-04 task 5

Repository licence (Lab-03): MIT.

## Make-or-reuse table


| Need                         | Options considered                               | Decision                 | Reason                                                                                                                                                                                                                              | Licence                | Pinned version | Maintained? (date of last release)                                                    |
| ---------------------------- | ------------------------------------------------ | ------------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------- | -------------- | ------------------------------------------------------------------------------------- |
| Unit testing                 | GoogleTest, Catch2, doctest                      | Reuse                    | Widely used, first-class CMake and CTest support, already used for our domain tests since Lab-03                                                                                                                                    | BSD-3-Clause           | v1.17.0        | TODO: date of v1.17.0 on https://github.com/google/googletest/releases                |
| File storage (CSV)           | rapidcsv, fast-cpp-csv-parser, our own parser    | Reuse                    | Lab-02 chose CSV files (`data/*.csv`). Our own reader `src/event_csv.cpp` splits on commas, so it cannot handle quoted fields (a title containing a comma would break it). rapidcsv is header-only and reads columns by header name | BSD-3-Clause           | v9.09          | TODO: year of v9.09 (released 21 Nov) on https://github.com/d99kris/rapidcsv/releases |
| Date and time (24-hour rule) | std::chrono (C++20), Howard Hinnant date library | Reuse (standard library) | Already part of C++20, so no extra dependency                                                                                                                                                                                       | n/a (standard library) | n/a            | n/a                                                                                   |
| CLI input handling           | std::cin / getline, CLI11                        | Build                    | A simple console menu needs little parsing                                                                                                                                                                                          | n/a                    | n/a            | n/a                                                                                   |
| Registration rules           | none (club-specific logic)                       | Build                    | Core business logic of Club Hub, no library fits                                                                                                                                                                                    | n/a                    | n/a            | n/a                                                                                   |
| Reminders                    | OS task schedulers, timer libraries              | Defer                    | Not needed in the first iteration, to be scoped later                                                                                                                                                                               | n/a                    | n/a            | n/a                                                                                   |
| Monthly report               | std::format, fmt, hand-written output            | Build                    | Plain text/CSV output built from data we already load                                                                                                                                                                               | n/a                    | n/a            | n/a                                                                                   |
| Logging                      | spdlog, std::clog                                | Defer                    | std::clog is enough for now, spdlog is the candidate if we need more                                                                                                                                                                | n/a                    | n/a            | n/a                                                                                   |

## Licence check

Repository licence (Lab-03): MIT.


| Library    | Version | Licence      | Compatible with our MIT repository? | What we must do                                                                                                                                                                                |
| ---------- | ------- | ------------ | ----------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| GoogleTest | v1.17.0 | BSD-3-Clause | Yes                                 | Keep its copyright notice and licence text (`licenses/googletest-LICENSE.txt`) and list it in `THIRD_PARTY_NOTICES.md`. We use it only for tests and do not ship it.                           |
| rapidcsv   | v9.09   | BSD-3-Clause | Yes                                 | Keep its copyright notice and licence text, add it to`licenses/` and to `THIRD_PARTY_NOTICES.md`. It is header-only, so if we ship a binary that uses it, the notice must go with that binary. |

**Why they are compatible:** BSD-3-Clause is a permissive licence, like MIT. It lets us use, modify and redistribute the code inside a project under a different licence, as long as we keep the copyright notice and licence text, and do not use the authors' names to promote Club Hub. Nothing in it forces us to change our MIT licence or publish our own code under different terms.

**What a GPL library would require:** if we linked a GPL library into Club Hub, the combined program would count as a derivative work. We would have to distribute the whole program under GPL terms and offer its source code to anyone who receives it, so MIT could no longer be the licence of the combined program. This also affects future student teams who fork Club Hub, because they would inherit the GPL obligations. That is why we only chose permissive libraries (BSD-3-Clause and MIT).


## Verification

Command, from a clean build folder:

rm -rf build
cmake -S . -B build && cmake --build build && ctest --test-dir build -C Debug --output-on-failure
Environment: Windows, Visual Studio 18 2026 generator, MSVC 19.51.36260.0, CMake 4.5.0-rc1, 2026-12-08.

14/14 Test #14: CsvSmokeTest.ReadsEventTitlesAndCapacities ..........   Passed    0.02 sec

100% tests passed out of 14

Total Test time (real) =   0.24 sec
All 14 tests passed: 13 existing tests plus the smoke test `CsvSmokeTest.ReadsEventTitlesAndCapacities`, which reads two events from `tests/data/events.csv` through rapidcsv and checks a title and a capacity.
