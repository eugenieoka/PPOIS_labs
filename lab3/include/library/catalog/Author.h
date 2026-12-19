#pragma once

#include <cstdint>
#include <string>

#include "library/core/PersonName.h"

namespace library {

class Author {
public:
    Author(int64_t authorId, PersonName name, std::string biography, std::string country);

    [[nodiscard]] int64_t authorId() const noexcept { return authorId_; }
    [[nodiscard]] const PersonName& name() const noexcept { return name_; }
    [[nodiscard]] const std::string& biography() const noexcept { return biography_; }
    [[nodiscard]] const std::string& country() const noexcept { return country_; }
    [[nodiscard]] bool matches(const std::string& query) const;
    [[nodiscard]] std::string summary() const;
    [[nodiscard]] bool isForeignFor(const std::string& country) const;

private:
    int64_t authorId_ = 0;
    PersonName name_;
    std::string biography_;
    std::string country_;
};

} // namespace library
