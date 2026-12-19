#include "library/members/StudentMember.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidMemberDataException.h"

#include <utility>

namespace library {

StudentMember::StudentMember(int64_t memberId, LibraryCard card, PersonName name, Address address,
                             ContactInfo contact, LibraryDate registeredOn,
                             std::string university, std::string studentId, double discountRate)
    : Member(memberId, std::move(card), std::move(name), std::move(address), std::move(contact),
             registeredOn),
      university_(std::move(university)),
      studentId_(std::move(studentId)),
      discountRate_(discountRate) {
    if (university_.empty() || studentId_.empty()) {
        throw InvalidMemberDataException("Student member requires university and student id");
    }
    if (discountRate_ < 0.0 || discountRate_ > 1.0) {
        throw InvalidMemberDataException("Student discount rate must be within 0..1");
    }
}

int StudentMember::borrowLimit() const noexcept {
    return constants::kStudentBorrowLimit;
}

int StudentMember::loanDays() const noexcept {
    return constants::kStudentLoanDays;
}

std::string StudentMember::membershipClass() const {
    return "Student";
}

Money StudentMember::discountFine(const Money& fine) const {
    return fine.multiply(1.0 - discountRate_);
}

} // namespace library
