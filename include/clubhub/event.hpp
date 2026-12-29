// SPDX-License-Identifier: MIT
// Copyright (c) 2026 longblackcoffee, ITC Club Hub contributors
#pragma once
#include <chrono>
#include <string>

namespace clubhub {

using TimePoint = std::chrono::sys_seconds;

class Event {
public:
    Event(int id, std::string title, TimePoint start,
    std::string location, int capacity,
    std::string description = "");

    int id() const noexcept { return id_; }
    const std::string& title() const noexcept { return title_; }
    TimePoint start() const noexcept { return start_; }
    const std::string& location() const noexcept { return location_; }
    int capacity() const noexcept { return capacity_; }
    const std::string& description() const noexcept { return description_; }

    bool isInPast(TimePoint now) const noexcept { return start_ <= now; }

private:
    int id_;
    std::string title_;
    TimePoint start_;
    std::string location_;
    int capacity_;
    std::string description_;
};

TimePoint parseTimePoint(const std::string& text);
std::string formatTimePoint(TimePoint t);

}
