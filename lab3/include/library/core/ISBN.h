#pragma once

#include <string>

namespace library {

class ISBN {
public:
    explicit ISBN(const std::string& value);

    [[nodiscard]] static bool isValid(const std::string& value) noexcept;
    [[nodiscard]] const std::string& value() const noexcept { return value_; }
    [[nodiscard]] bool isIsbn13() const noexcept;
    [[nodiscard]] std::string format() const;

    bool operator==(const ISBN& other) const noexcept;

private:
    std::string value_;
};

} // namespace library
