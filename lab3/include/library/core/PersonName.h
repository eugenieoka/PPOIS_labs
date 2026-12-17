#pragma once

#include <string>

namespace library {

class PersonName {
public:
    PersonName(std::string firstName, std::string lastName);

    [[nodiscard]] const std::string& firstName() const noexcept { return firstName_; }
    [[nodiscard]] const std::string& lastName() const noexcept { return lastName_; }
    [[nodiscard]] std::string fullName() const;
    [[nodiscard]] std::string initials() const;
    [[nodiscard]] std::string shortName() const;
    [[nodiscard]] bool sameAs(const PersonName& other) const noexcept;

private:
    std::string firstName_;
    std::string lastName_;
};

} // namespace library
