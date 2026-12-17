#include "library/core/LibraryDate.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidDateException.h"

#include <array>
#include <iomanip>
#include <sstream>

namespace library {
namespace {

bool isLeapYear(int year) noexcept {
    const bool divisibleByFour = year % constants::kLeapYearDivisor == 0;
    const bool isCentury = year % constants::kCenturyDivisor == 0;
    const bool divisibleByFourCenturies = year % constants::kFourCenturyDivisor == 0;
    return divisibleByFour && (!isCentury || divisibleByFourCenturies);
}

int daysInMonth(int month, int year) noexcept {
    static constexpr std::array<int, constants::kMonthsPerYear> kMonthDays = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return constants::kFebLeapDay;
    }
    return kMonthDays[static_cast<std::size_t>(month - 1)];
}

long long daysBeforeYear(int year) noexcept {
    const long long previousYears = static_cast<long long>(year - 1);
    return constants::kDaysPerYear * previousYears + previousYears / constants::kLeapYearDivisor -
           previousYears / constants::kCenturyDivisor +
           previousYears / constants::kFourCenturyDivisor;
}

long long toSerialDay(const LibraryDate& date) noexcept {
    long long serial = daysBeforeYear(date.year()) + date.day();
    for (int month = 1; month < date.month(); ++month) {
        serial += daysInMonth(month, date.year());
    }
    return serial;
}

LibraryDate fromSerialDay(long long serial) {
    int low = constants::kMinYear;
    int high = constants::kMaxYear;
    while (low < high) {
        const int middle = (low + high + 1) / 2;
        if (daysBeforeYear(middle) < serial) {
            low = middle;
        } else {
            high = middle - 1;
        }
    }
    long long remaining = serial - daysBeforeYear(low);
    int month = 1;
    while (remaining > daysInMonth(month, low)) {
        remaining -= daysInMonth(month, low);
        ++month;
    }
    return LibraryDate(static_cast<int>(remaining), month, low);
}

} // namespace

LibraryDate::LibraryDate(int day, int month, int year) : day_(day), month_(month), year_(year) {
    if (!isValidDate(day, month, year)) {
        throw InvalidDateException("Invalid calendar date");
    }
}

bool LibraryDate::isValidDate(int day, int month, int year) noexcept {
    if (year < constants::kMinYear || year > constants::kMaxYear) {
        return false;
    }
    if (month < 1 || month > constants::kMonthsPerYear) {
        return false;
    }
    return day >= 1 && day <= daysInMonth(month, year);
}

bool LibraryDate::isBefore(const LibraryDate& other) const noexcept {
    return toSerialDay(*this) < toSerialDay(other);
}

bool LibraryDate::isAfter(const LibraryDate& other) const noexcept {
    return toSerialDay(*this) > toSerialDay(other);
}

bool LibraryDate::sameDay(const LibraryDate& other) const noexcept {
    return day_ == other.day_ && month_ == other.month_ && year_ == other.year_;
}

LibraryDate LibraryDate::addDays(int days) const {
    const long long target = toSerialDay(*this) + days;
    const long long minimum = daysBeforeYear(constants::kMinYear) + 1;
    const int lastYearDays = isLeapYear(constants::kMaxYear) ? 366 : 365;
    const long long maximum = daysBeforeYear(constants::kMaxYear) + lastYearDays;
    if (target < minimum || target > maximum) {
        throw InvalidDateException("Resulting date is out of supported range");
    }
    return fromSerialDay(target);
}

int LibraryDate::daysUntil(const LibraryDate& other) const noexcept {
    return static_cast<int>(toSerialDay(other) - toSerialDay(*this));
}

std::string LibraryDate::toString() const {
    std::ostringstream out;
    out << std::setfill('0') << std::setw(2) << day_ << '.' << std::setw(2) << month_ << '.'
        << std::setw(4) << year_;
    return out.str();
}

} // namespace library
