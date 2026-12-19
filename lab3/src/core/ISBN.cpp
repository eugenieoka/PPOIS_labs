#include "library/core/ISBN.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidIsbnException.h"

#include <cctype>

namespace library {
namespace {

std::string normalize(const std::string& raw) {
    std::string normalized;
    normalized.reserve(raw.size());
    for (const char symbol : raw) {
        if (symbol != '-' && !std::isspace(static_cast<unsigned char>(symbol))) {
            normalized.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(symbol))));
        }
    }
    return normalized;
}

bool hasValidIsbn10Characters(const std::string& value) noexcept {
    for (std::size_t index = 0; index < value.size(); ++index) {
        const char symbol = value[index];
        const bool isLast = index + 1 == value.size();
        if (std::isdigit(static_cast<unsigned char>(symbol))) {
            continue;
        }
        if (isLast && symbol == 'X') {
            continue;
        }
        return false;
    }
    return true;
}

bool isValidIsbn10Checksum(const std::string& value) noexcept {
    int sum = 0;
    for (std::size_t index = 0; index < value.size(); ++index) {
        const char symbol = value[index];
        const int digit = symbol == 'X' ? constants::kIsbnCheckDigitX : symbol - '0';
        const int weight = constants::kIsbn10Length - static_cast<int>(index);
        sum += digit * weight;
    }
    return sum % constants::kIsbn10Modulus == 0;
}

bool isValidIsbn13Checksum(const std::string& value) noexcept {
    int sum = 0;
    for (std::size_t index = 0; index < value.size(); ++index) {
        const int digit = value[index] - '0';
        const int weight = index % 2 == 0 ? 1 : constants::kIsbn13WeightAlternate;
        sum += digit * weight;
    }
    return sum % constants::kIsbn13Modulus == 0;
}

bool hasOnlyDigits(const std::string& value) noexcept {
    for (const char symbol : value) {
        if (!std::isdigit(static_cast<unsigned char>(symbol))) {
            return false;
        }
    }
    return true;
}

} // namespace

ISBN::ISBN(const std::string& value) : value_(normalize(value)) {
    if (!isValid(value_)) {
        throw InvalidIsbnException("Invalid ISBN value: " + value_);
    }
}

bool ISBN::isValid(const std::string& value) noexcept {
    const std::string normalized = normalize(value);
    if (static_cast<int>(normalized.size()) == constants::kIsbn10Length) {
        return hasValidIsbn10Characters(normalized) && isValidIsbn10Checksum(normalized);
    }
    if (static_cast<int>(normalized.size()) == constants::kIsbn13Length) {
        return hasOnlyDigits(normalized) && isValidIsbn13Checksum(normalized);
    }
    return false;
}

bool ISBN::isIsbn13() const noexcept {
    return static_cast<int>(value_.size()) == constants::kIsbn13Length;
}

std::string ISBN::format() const {
    if (isIsbn13()) {
        const std::size_t groupEnd =
            static_cast<std::size_t>(constants::kIsbn13GroupPrefixLength);
        const std::size_t registrantEnd =
            groupEnd + static_cast<std::size_t>(constants::kIsbn13RegistrantLength);
        const std::size_t publicationEnd =
            registrantEnd + static_cast<std::size_t>(constants::kIsbn13PublicationLength);
        const std::size_t titleEnd =
            publicationEnd + static_cast<std::size_t>(constants::kIsbn13TitleLength);
        return value_.substr(0, groupEnd) + "-" + value_.substr(groupEnd, 1) + "-" +
               value_.substr(registrantEnd, static_cast<std::size_t>(constants::kIsbn13PublicationLength)) +
               "-" +
               value_.substr(publicationEnd, static_cast<std::size_t>(constants::kIsbn13TitleLength)) +
               "-" + value_.substr(titleEnd, 1);
    }
    const std::size_t groupEnd = static_cast<std::size_t>(constants::kIsbn10GroupLength);
    const std::size_t registrantEnd =
        groupEnd + static_cast<std::size_t>(constants::kIsbn10RegistrantLength);
    const std::size_t publicationEnd =
        registrantEnd + static_cast<std::size_t>(constants::kIsbn10PublicationLength);
    return value_.substr(0, groupEnd) + "-" + value_.substr(groupEnd, 3) + "-" +
           value_.substr(registrantEnd, static_cast<std::size_t>(constants::kIsbn10PublicationLength)) +
           "-" + value_.substr(publicationEnd, 1);
}

bool ISBN::operator==(const ISBN& other) const noexcept {
    return value_ == other.value_;
}

} // namespace library
