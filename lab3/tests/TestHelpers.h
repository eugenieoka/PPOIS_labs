#pragma once

#include <string>

#include "library/core/Address.h"
#include "library/core/ContactInfo.h"
#include "library/core/ISBN.h"
#include "library/core/LibraryDate.h"
#include "library/core/Money.h"
#include "library/core/PersonName.h"

namespace library::test {

inline LibraryDate date(int day = 15, int month = 11, int year = 2026) {
    return LibraryDate(day, month, year);
}

inline Money money(double amount = 100.0, const std::string& currency = "RUB") {
    return Money(amount, currency);
}

inline PersonName personName(const std::string& firstName = "Anna",
                             const std::string& lastName = "Smirnova") {
    return PersonName(firstName, lastName);
}

inline ContactInfo contact(const std::string& email = "anna@example.com",
                           const std::string& phone = "+7-900-000-00-02") {
    return ContactInfo(email, phone);
}

inline Address address(const std::string& street = "Main street",
                       const std::string& city = "Moscow",
                       const std::string& postalCode = "101000",
                       const std::string& building = "1") {
    return Address(street, city, postalCode, building);
}

inline ISBN isbn13() {
    return ISBN("9780306406157");
}

inline ISBN isbn10() {
    return ISBN("0306406152");
}

} // namespace library::test
