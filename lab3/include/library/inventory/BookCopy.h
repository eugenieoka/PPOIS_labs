#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "library/Enums.h"
#include "library/catalog/CatalogItem.h"
#include "library/core/LibraryDate.h"

namespace library {

class BookCopy {
public:
    BookCopy(int64_t copyId, std::shared_ptr<CatalogItem> item, std::string inventoryNumber,
             CopyCondition condition, std::string shelfCode, LibraryDate acquiredOn);

    [[nodiscard]] int64_t copyId() const noexcept { return copyId_; }
    [[nodiscard]] const std::shared_ptr<CatalogItem>& item() const noexcept { return item_; }
    [[nodiscard]] const std::string& inventoryNumber() const noexcept { return inventoryNumber_; }
    [[nodiscard]] CopyCondition condition() const noexcept { return condition_; }
    [[nodiscard]] CopyStatus status() const noexcept { return status_; }
    [[nodiscard]] const std::string& shelfCode() const noexcept { return shelfCode_; }
    [[nodiscard]] const LibraryDate& acquiredOn() const noexcept { return acquiredOn_; }
    [[nodiscard]] bool isAvailable() const noexcept;
    [[nodiscard]] const char* conditionLabel() const noexcept;

    void borrow();
    void returnCopy();
    void sendToRepair();
    void completeRepair(CopyCondition newCondition);
    void markLost();
    void withdraw();
    void relocate(std::string shelfCode);

private:
    int64_t copyId_ = 0;
    std::shared_ptr<CatalogItem> item_;
    std::string inventoryNumber_;
    CopyCondition condition_ = CopyCondition::Good;
    CopyStatus status_ = CopyStatus::Available;
    std::string shelfCode_;
    LibraryDate acquiredOn_;
};

} // namespace library
