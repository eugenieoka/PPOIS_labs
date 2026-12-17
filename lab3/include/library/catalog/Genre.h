#pragma once

#include <string>

namespace library {

class Genre {
public:
    Genre(std::string code, std::string name, std::string description);

    [[nodiscard]] const std::string& code() const noexcept { return code_; }
    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] const std::string& description() const noexcept { return description_; }
    [[nodiscard]] bool matches(const std::string& query) const;
    [[nodiscard]] std::string label() const;

private:
    std::string code_;
    std::string name_;
    std::string description_;
};

} // namespace library
