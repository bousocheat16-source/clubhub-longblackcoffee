// include/clubhub/student.hpp
#pragma once

#include <optional>
#include <string>
#include <utility>

namespace clubhub {

class Student {
public:
    Student(std::string id,
            std::string name,
            std::string email,
            std::optional<std::string> phone = std::nullopt)
        : id_(std::move(id)),
          name_(std::move(name)),
          email_(std::move(email)),
          phone_(std::move(phone)) {}

    const std::string& id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& email() const { return email_; }
    const std::optional<std::string>& phone() const { return phone_; }

private:
    std::string id_;
    std::string name_;
    std::string email_;
    std::optional<std::string> phone_;
};

} // namespace clubhub
