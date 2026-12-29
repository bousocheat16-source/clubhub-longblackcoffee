#pragma once

#include <optional>
#include "clubhub/event.hpp"

namespace clubhub {

class EventRepository {
public:
    virtual ~EventRepository() = default;
    virtual std::optional<Event> findById(int eventId) const = 0;
};

} // namespace clubhub