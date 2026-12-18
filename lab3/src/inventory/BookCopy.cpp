#include "library/inventory/BookCopy.h"

#include "library/exceptions/InvalidInventoryDataException.h"
#include "library/exceptions/InvalidCopyStateException.h"

#include <utility>

namespace library {

BookCopy::BookCopy(int64_t copyId, std::shared_ptr<CatalogItem> item,
                   std::string inventoryNumber, CopyCondition condition, std::string shelfCode,
                   LibraryDate acquiredOn)
    : copyId_(copyId),
      item_(std::move(item)),
      inventoryNumber_(std::move(inventoryNumber)),
      condition_(condition),
      shelfCode_(std::move(shelfCode)),
      acquiredOn_(acquiredOn) {
    if (copyId_ <= 0) {
        throw InvalidInventoryDataException("Copy id must be positive");
    }
    if (!item_) {
        throw InvalidInventoryDataException("Copy requires a catalog item");
    }
    if (inventoryNumber_.empty() || shelfCode_.empty()) {
        throw InvalidInventoryDataException("Copy requires inventory number and shelf code");
    }
    if (condition_ == CopyCondition::Lost) {
        status_ = CopyStatus::Lost;
    }
}

bool BookCopy::isAvailable() const noexcept {
    return status_ == CopyStatus::Available;
}

const char* BookCopy::conditionLabel() const noexcept {
    return toString(condition_);
}

void BookCopy::borrow() {
    if (status_ != CopyStatus::Available) {
        throw InvalidCopyStateException("Copy is not available for loan");
    }
    status_ = CopyStatus::OnLoan;
}

void BookCopy::returnCopy() {
    if (status_ != CopyStatus::OnLoan) {
        throw InvalidCopyStateException("Only a loaned copy can be returned");
    }
    status_ = CopyStatus::Available;
}

void BookCopy::sendToRepair() {
    if (status_ != CopyStatus::Available && status_ != CopyStatus::OnLoan) {
        throw InvalidCopyStateException("Copy cannot be sent to repair in its current state");
    }
    status_ = CopyStatus::InRepair;
}

void BookCopy::completeRepair(CopyCondition newCondition) {
    if (status_ != CopyStatus::InRepair) {
        throw InvalidCopyStateException("Copy is not under repair");
    }
    if (newCondition == CopyCondition::Lost) {
        throw InvalidCopyStateException("Repaired copy cannot have Lost condition");
    }
    condition_ = newCondition;
    status_ = CopyStatus::Available;
}

void BookCopy::markLost() {
    if (status_ == CopyStatus::Withdrawn) {
        throw InvalidCopyStateException("Withdrawn copy cannot be marked lost");
    }
    status_ = CopyStatus::Lost;
    condition_ = CopyCondition::Lost;
}

void BookCopy::withdraw() {
    if (status_ != CopyStatus::Available) {
        throw InvalidCopyStateException("Only an available copy can be withdrawn");
    }
    status_ = CopyStatus::Withdrawn;
}

void BookCopy::relocate(std::string shelfCode) {
    if (status_ == CopyStatus::Lost || status_ == CopyStatus::Withdrawn) {
        throw InvalidCopyStateException("Lost or withdrawn copy cannot be relocated");
    }
    if (shelfCode.empty()) {
        throw InvalidInventoryDataException("Shelf code must not be empty");
    }
    shelfCode_ = std::move(shelfCode);
}

} // namespace library
