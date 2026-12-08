# Reuse inventory · Club Hub core

Version 0.1 · 2026-12-08 · Lab-04 task 5

Repository licence (Lab-03): MIT.

## Make-or-reuse table

| Need | Options considered | Decision | Reason | Licence | Pinned version | Maintained? (date of last release) |
|------|--------------------|----------|--------|---------|----------------|------------------------------------|
| Unit testing | GoogleTest, Catch2, doctest | Reuse | Widely used, first-class CMake and CTest support, already used for our domain tests since Lab-03 | BSD-3-Clause | v1.17.0 | TODO: date of v1.17.0 on https://github.com/google/googletest/releases |
| File storage (CSV) | rapidcsv, fast-cpp-csv-parser, our own parser | Reuse | Lab-02 chose CSV files (`data/*.csv`). Our own reader `src/event_csv.cpp` splits on commas, so it cannot handle quoted fields (a title containing a comma would break it). rapidcsv is header-only and reads columns by header name | BSD-3-Clause | v9.09 | TODO: year of v9.09 (released 21 Nov) on https://github.com/d99kris/rapidcsv/releases |
| Date and time (24-hour rule) | std::chrono (C++20), Howard Hinnant date library | Reuse (standard library) | Already part of C++20, so no extra dependency | n/a (standard library) | n/a | n/a |
| CLI input handling | std::cin / getline, CLI11 | Build | A simple console menu needs little parsing | n/a | n/a | n/a |
| Registration rules | none (club-specific logic) | Build | Core business logic of Club Hub, no library fits | n/a | n/a | n/a |
| Reminders | OS task schedulers, timer libraries | Defer | Not needed in the first iteration, to be scoped later | n/a | n/a | n/a |
| Monthly report | std::format, fmt, hand-written output | Build | Plain text/CSV output built from data we already load | n/a | n/a | n/a |
| Logging | spdlog, std::clog | Defer | std::clog is enough for now, spdlog is the candidate if we need more | n/a | n/a | n/a |
