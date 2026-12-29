cat << 'EOF' > src/club.cpp
#include "clubhub/club.hpp"
#include <utility>

namespace clubhub {

Club::Club(int id, std::string name, std::string description, ClubStatus status)
    : id_(id),
      name_(std::move(name)),
      description_(std::move(description)),
      status_(status) {}

void Club::approve() {
  status_ = ClubStatus::Approved;
}

void Club::publish(const Event& e) {
  if (status_ != ClubStatus::Approved) {
    throw std::logic_error("Only approved clubs can publish events (BR-05).");
  }
  events_.push_back(e);
}

} // namespace clubhub
EOF
