// SPDX-License-Identifier: MIT
// Copyright (c) 2026 longblackcoffee, ITC Club Hub contributors
#include "clubhub/event.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace clubhub {

Event::Event(int id, std::string title, TimePoint start,
             std::string location, int capacity,
             std::string description)
    : id_{id}, title_{std::move(title)}, start_{start},
      location_{std::move(location)}, capacity_{capacity}, description_{std::move(description)} {
    if (id_ <= 0 || title_.empty()) {
    throw std::invalid_argument{"id must be positive and title must not be empty"};
  }
    if (capacity_ <= 0) {
        throw std::invalid_argument{"capacity must be positive"};
    }
}

TimePoint parseTimePoint(const std::string& text) {
    using namespace std::chrono;
    std::istringstream in{text};
    int y{}, mo{}, d{}, h{}, mi{};
    char dash1{}, dash2{}, colon{};
    
    // Read the date part first
    if (!(in >> y >> dash1 >> mo >> dash2 >> d)) {
        throw std::invalid_argument{"bad date-time '" + text + "'"};
    }
    
    // Consume standard white spaces separating date and time strings cleanly
    in >> std::ws;
    
    // Read the remaining hour-minute layout tokens
    if (!(in >> h >> colon >> mi)) {
        throw std::invalid_argument{"bad date-time '" + text + "'"};
    }
    
    char extra;
    bool explicit_check = false;
    if (in >> extra) {
        explicit_check = true;
    }

    const year_month_day date{year{y}, month{static_cast<unsigned>(mo)}, day{static_cast<unsigned>(d)}};
    
    if (explicit_check || dash1 != '-' || dash2 != '-' || colon != ':' ||
        !date.ok() || h < 0 || h > 23 || mi < 0 || mi > 59) {
        throw std::invalid_argument{"bad date-time '" + text + "'"};
    }
    
    return sys_days{date} + hours{h} + minutes{mi};
}

std::string formatTimePoint(TimePoint t) {
    using namespace std::chrono;
    const auto midnight = floor<days>(t);
    const year_month_day date{midnight};
    const hh_mm_ss time{t - midnight};
    std::ostringstream out;
    out << std::setfill('0') << static_cast<int>(date.year()) << '-'
        << std::setw(2) << static_cast<unsigned>(date.month()) << '-'
        << std::setw(2) << static_cast<unsigned>(date.day()) << ' '
        << std::setw(2) << time.hours().count() << ':'
        << std::setw(2) << time.minutes().count();
    return out.str();
}

} // namespace clubhub

