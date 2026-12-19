#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "library/circulation/CirculationDesk.h"
#include "library/circulation/FeePayment.h"
#include "library/circulation/FineLedger.h"
#include "library/staff/Librarian.h"

namespace library {

class CirculationLibrarian : public Librarian {
public:
    CirculationLibrarian(int64_t staffId, PersonName name, ContactInfo contact, LibraryDate hireDate,
                         std::string deskNumber);

    [[nodiscard]] const std::string& deskNumber() const noexcept { return deskNumber_; }
    [[nodiscard]] int processedOperations() const noexcept { return processedOperations_; }
    [[nodiscard]] std::string roleName() const override;

    [[nodiscard]] std::shared_ptr<Loan> checkoutFor(CirculationDesk& desk,
                                                    std::shared_ptr<BookCopy> copy,
                                                    std::shared_ptr<Member> member,
                                                    LibraryDate today);
    void acceptReturnFor(CirculationDesk& desk, int64_t loanId, LibraryDate today);
    [[nodiscard]] std::shared_ptr<FeePayment> collectFine(FineLedger& ledger, int64_t fineId,
                                                          const Money& amount,
                                                          PaymentMethod method,
                                                          LibraryDate paidOn);

private:
    std::string deskNumber_;
    int processedOperations_ = 0;
};

} // namespace library
