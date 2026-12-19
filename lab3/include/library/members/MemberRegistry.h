#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/Enums.h"
#include "library/members/Member.h"

namespace library {

class MemberRegistry {
public:
    void registerMember(std::shared_ptr<Member> member);
    [[nodiscard]] std::shared_ptr<Member> findById(int64_t memberId) const;
    [[nodiscard]] std::shared_ptr<Member> findByCardNumber(const std::string& cardNumber) const;
    void suspendMember(int64_t memberId);
    void reinstateMember(int64_t memberId);
    void closeMember(int64_t memberId);
    void renewCard(int64_t memberId, LibraryDate newExpiresOn);
    [[nodiscard]] std::vector<std::shared_ptr<Member>> activeMembers() const;
    [[nodiscard]] std::size_t countByStatus(MemberStatus status) const noexcept;
    [[nodiscard]] std::size_t totalMembers() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<Member>>& members() const noexcept {
        return members_;
    }
    void clear() noexcept;

private:
    std::vector<std::shared_ptr<Member>> members_;
};

} // namespace library
