#pragma once

#include <cstdint>
#include <string>

#include "library/core/LibraryDate.h"

namespace library {

class LibraryCard {
public:
    LibraryCard(std::string cardNumber, int64_t memberId, LibraryDate issuedOn,
                LibraryDate expiresOn);

    [[nodiscard]] const std::string& cardNumber() const noexcept { return cardNumber_; }
    [[nodiscard]] int64_t memberId() const noexcept { return memberId_; }
    [[nodiscard]] const LibraryDate& issuedOn() const noexcept { return issuedOn_; }
    [[nodiscard]] const LibraryDate& expiresOn() const noexcept { return expiresOn_; }
    [[nodiscard]] bool active() const noexcept { return active_; }

    [[nodiscard]] bool isValidOn(const LibraryDate& date) const noexcept;
    [[nodiscard]] bool isExpiredOn(const LibraryDate& date) const noexcept;
    void renew(LibraryDate newExpiresOn);
    void deactivate() noexcept;
    void activate() noexcept;

private:
    std::string cardNumber_;
    int64_t memberId_ = 0;
    LibraryDate issuedOn_;
    LibraryDate expiresOn_;
    bool active_ = true;
};

} // namespace library
