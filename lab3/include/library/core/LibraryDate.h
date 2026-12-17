#pragma once

#include <string>

namespace library {

class LibraryDate {
public:
    LibraryDate() = default;
    LibraryDate(int day, int month, int year);

    [[nodiscard]] static bool isValidDate(int day, int month, int year) noexcept;
    [[nodiscard]] int day() const noexcept { return day_; }
    [[nodiscard]] int month() const noexcept { return month_; }
    [[nodiscard]] int year() const noexcept { return year_; }

    [[nodiscard]] bool isBefore(const LibraryDate& other) const noexcept;
    [[nodiscard]] bool isAfter(const LibraryDate& other) const noexcept;
    [[nodiscard]] bool sameDay(const LibraryDate& other) const noexcept;
    [[nodiscard]] LibraryDate addDays(int days) const;
    [[nodiscard]] int daysUntil(const LibraryDate& other) const noexcept;
    [[nodiscard]] std::string toString() const;

private:
    int day_ = 1;
    int month_ = 1;
    int year_ = 2000;
};

} // namespace library
