#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace library {

class Shelf {
public:
    Shelf(int64_t shelfId, std::string code, int capacity);

    [[nodiscard]] int64_t shelfId() const noexcept { return shelfId_; }
    [[nodiscard]] const std::string& code() const noexcept { return code_; }
    [[nodiscard]] int capacity() const noexcept { return capacity_; }
    [[nodiscard]] const std::vector<int64_t>& copyIds() const noexcept { return copyIds_; }
    [[nodiscard]] int freeSlots() const noexcept;
    [[nodiscard]] bool isFull() const noexcept;
    [[nodiscard]] bool contains(int64_t copyId) const noexcept;

    void placeCopy(int64_t copyId);
    void removeCopy(int64_t copyId);

private:
    int64_t shelfId_ = 0;
    std::string code_;
    int capacity_ = 0;
    std::vector<int64_t> copyIds_;
};

} // namespace library
