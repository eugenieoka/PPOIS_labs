#include "library/staff/CirculationLibrarian.h"

#include "library/exceptions/InvalidStaffDataException.h"

#include <utility>

namespace library {

CirculationLibrarian::CirculationLibrarian(int64_t staffId, PersonName name, ContactInfo contact,
                                           LibraryDate hireDate, std::string deskNumber)
    : Librarian(staffId, std::move(name), std::move(contact), hireDate),
      deskNumber_(std::move(deskNumber)) {
    if (deskNumber_.empty()) {
        throw InvalidStaffDataException("Desk number must not be empty");
    }
}

std::string CirculationLibrarian::roleName() const {
    return "CirculationLibrarian";
}

std::shared_ptr<Loan> CirculationLibrarian::checkoutFor(CirculationDesk& desk,
                                                        std::shared_ptr<BookCopy> copy,
                                                        std::shared_ptr<Member> member,
                                                        LibraryDate today) {
    if (!isActive()) {
        throw InvalidStaffDataException("Inactive librarian cannot process checkout");
    }
    auto loan = desk.checkout(std::move(copy), std::move(member), today);
    ++processedOperations_;
    return loan;
}

void CirculationLibrarian::acceptReturnFor(CirculationDesk& desk, int64_t loanId,
                                           LibraryDate today) {
    if (!isActive()) {
        throw InvalidStaffDataException("Inactive librarian cannot accept returns");
    }
    desk.acceptReturn(loanId, today);
    ++processedOperations_;
}

std::shared_ptr<FeePayment> CirculationLibrarian::collectFine(FineLedger& ledger, int64_t fineId,
                                                              const Money& amount,
                                                              PaymentMethod method,
                                                              LibraryDate paidOn) {
    if (!isActive()) {
        throw InvalidStaffDataException("Inactive librarian cannot collect fines");
    }
    auto payment = ledger.payFine(fineId, amount, method, paidOn);
    ++processedOperations_;
    return payment;
}

} // namespace library
