#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/inventory/Bookcase.h"

namespace library {

class LibraryHall {
public:
    LibraryHall(int64_t hallId, std::string name);

    [[nodiscard]] int64_t hallId() const noexcept { return hallId_; }
    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] const std::vector<std::shared_ptr<Bookcase>>& bookcases() const noexcept {
        return bookcases_;
    }

    void addBookcase(std::shared_ptr<Bookcase> bookcase);
    [[nodiscard]] std::shared_ptr<Bookcase> findBookcase(int64_t bookcaseId) const;
    [[nodiscard]] int totalCapacity() const noexcept;
    [[nodiscard]] int freeCapacity() const noexcept;

private:
    int64_t hallId_ = 0;
    std::string name_;
    std::vector<std::shared_ptr<Bookcase>> bookcases_;
};

} // namespace library
