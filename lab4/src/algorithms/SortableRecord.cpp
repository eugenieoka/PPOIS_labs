#include "generic/algorithms/SortableRecord.h"

#include <ostream>
#include <tuple>
#include <utility>

namespace generic {

SortableRecord::SortableRecord(std::string name, int score)
    : name_(std::move(name)), score_(score) {}

const std::string& SortableRecord::name() const noexcept {
    return name_;
}

int SortableRecord::score() const noexcept {
    return score_;
}

bool SortableRecord::operator<(const SortableRecord& other) const noexcept {
    return std::tie(name_, score_) < std::tie(other.name_, other.score_);
}

bool SortableRecord::operator==(const SortableRecord& other) const noexcept {
    return name_ == other.name_ && score_ == other.score_;
}

std::ostream& operator<<(std::ostream& output, const SortableRecord& record) {
    output << record.name() << " (" << record.score() << ")";
    return output;
}

} // namespace generic
