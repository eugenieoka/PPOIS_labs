#pragma once

#include <iosfwd>
#include <string>

namespace generic {

class SortableRecord {
public:
    SortableRecord(std::string name, int score);

    [[nodiscard]] const std::string& name() const noexcept;
    [[nodiscard]] int score() const noexcept;

    bool operator<(const SortableRecord& other) const noexcept;
    bool operator==(const SortableRecord& other) const noexcept;

private:
    std::string name_;
    int score_;
};

std::ostream& operator<<(std::ostream& output, const SortableRecord& record);

} // namespace generic
