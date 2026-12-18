#pragma once

#include <string>

#include "library/members/Member.h"

namespace library {

class StudentMember : public Member {
public:
    StudentMember(int64_t memberId, LibraryCard card, PersonName name, Address address,
                  ContactInfo contact, LibraryDate registeredOn, std::string university,
                  std::string studentId, double discountRate);

    [[nodiscard]] const std::string& university() const noexcept { return university_; }
    [[nodiscard]] const std::string& studentId() const noexcept { return studentId_; }
    [[nodiscard]] double discountRate() const noexcept { return discountRate_; }

    [[nodiscard]] int borrowLimit() const noexcept override;
    [[nodiscard]] int loanDays() const noexcept override;
    [[nodiscard]] std::string membershipClass() const override;
    [[nodiscard]] Money discountFine(const Money& fine) const override;

private:
    std::string university_;
    std::string studentId_;
    double discountRate_ = 0.0;
};

} // namespace library
