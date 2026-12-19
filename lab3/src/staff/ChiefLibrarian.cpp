#include "library/staff/ChiefLibrarian.h"

#include "library/exceptions/InvalidStaffDataException.h"

#include <utility>

namespace library {

ChiefLibrarian::ChiefLibrarian(int64_t staffId, PersonName name, ContactInfo contact,
                               LibraryDate hireDate, std::string department)
    : Librarian(staffId, std::move(name), std::move(contact), hireDate),
      department_(std::move(department)) {
    if (department_.empty()) {
        throw InvalidStaffDataException("Department must not be empty");
    }
}

std::string ChiefLibrarian::roleName() const {
    return "ChiefLibrarian";
}

std::shared_ptr<AcquisitionRequest> ChiefLibrarian::approveAcquisition(AcquisitionsDesk& desk,
                                                                        int64_t requestId) {
    if (!isActive()) {
        throw InvalidStaffDataException("Inactive chief librarian cannot approve requests");
    }
    auto request = desk.approve(requestId);
    ++approvedRequests_;
    return request;
}

void ChiefLibrarian::updateDepartment(std::string department) {
    if (department.empty()) {
        throw InvalidStaffDataException("Department must not be empty");
    }
    department_ = std::move(department);
}

std::string ChiefLibrarian::reviewReport(const LibraryReport& report) const {
    return report.isHealthy() ? "Collection and fines are healthy" : "Attention required";
}

} // namespace library
