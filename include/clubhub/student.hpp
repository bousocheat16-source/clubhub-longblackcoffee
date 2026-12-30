#pragma once

#include <optional>
#include <string>
#include <string_view>

namespace clubhub {

class Student {
public:
    Student(std::string id, std::string name, std::string email);

    const std::string& id() const noexcept { return id_; }
    const std::string& name() const noexcept { return name_; }
    const std::string& email() const noexcept { return email_; }
    const std::optional<std::string>& phone() const noexcept { return phone_; }
    const std::optional<std::string>& facultyAndYear() const noexcept {
        return facultyAndYear_;
    }
    bool remindersByEmail() const noexcept { return remindByEmail_; }

    void giveSmsConsent(std::string phone);
    void withdrawSmsConsent() noexcept;
    void setEmailReminders(bool on) noexcept { remindByEmail_ = on; }
    void setFacultyAndYear(std::string value);
    void clearFacultyAndYear() noexcept { facultyAndYear_.reset(); }
    std::string redacted() const;

private:
    std::string id_;
    std::string name_;
    std::string email_;
    std::optional<std::string> phone_;
    std::optional<std::string> facultyAndYear_;
    bool remindByEmail_ = false;
};

std::string maskId(std::string_view id);

}