#include "clubhub/club.hpp"
#include <utility>

namespace clubhub {

Club::Club(int id, std::string name, std::string description,
           ClubStatus status, std::string category)
    : id_(id),
      name_(std::move(name)),
      description_(std::move(description)),
      status_(status),
      category_(std::move(category)) {}

void Club::approve() {
  status_ = ClubStatus::Approved;
}

void Club::reject() {
  status_ = ClubStatus::Rejected;
}

void Club::publish(const Event& e) {
  if (status_ != ClubStatus::Approved) {
    throw std::logic_error("Only approved clubs can publish events (BR-05).");
  }
  events_.push_back(e);
}

} // namespace clubhub