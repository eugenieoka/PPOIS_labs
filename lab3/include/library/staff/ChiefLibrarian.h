#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "library/analytics/LibraryReport.h"
#include "library/engagement/AcquisitionRequest.h"
#include "library/engagement/AcquisitionsDesk.h"
#include "library/staff/Librarian.h"

namespace library {

class ChiefLibrarian : public Librarian {
public:
    ChiefLibrarian(int64_t staffId, PersonName name, ContactInfo contact, LibraryDate hireDate,
                   std::string department);

    [[nodiscard]] const std::string& department() const noexcept { return department_; }
    [[nodiscard]] int approvedRequests() const noexcept { return approvedRequests_; }
    [[nodiscard]] std::string roleName() const override;

    [[nodiscard]] std::shared_ptr<AcquisitionRequest> approveAcquisition(
        AcquisitionsDesk& desk, int64_t requestId);
    void updateDepartment(std::string department);
    [[nodiscard]] std::string reviewReport(const LibraryReport& report) const;

private:
    std::string department_;
    int approvedRequests_ = 0;
};

} // namespace library
