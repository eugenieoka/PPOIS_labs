#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/inventory/Shelf.h"

namespace library {

class Bookcase {
public:
    Bookcase(int64_t bookcaseId, std::string name);

    [[nodiscard]] int64_t bookcaseId() const noexcept { return bookcaseId_; }
    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] const std::vector<std::shared_ptr<Shelf>>& shelves() const noexcept {
        return shelves_;
    }

    void addShelf(std::shared_ptr<Shelf> shelf);
    [[nodiscard]] std::shared_ptr<Shelf> findShelfByCode(const std::string& code) const;
    [[nodiscard]] int totalCapacity() const noexcept;
    [[nodiscard]] int freeCapacity() const noexcept;

private:
    int64_t bookcaseId_ = 0;
    std::string name_;
    std::vector<std::shared_ptr<Shelf>> shelves_;
};

} // namespace library
