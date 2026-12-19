#include "library/analytics/LibraryReport.h"

#include "library/Constants.h"
#include "library/catalog/LibraryCatalog.h"
#include "library/circulation/CirculationDesk.h"
#include "library/circulation/FineLedger.h"
#include "library/exceptions/InvalidReportException.h"
#include "library/inventory/InventoryRegistry.h"
#include "library/members/MemberRegistry.h"

#include <utility>

namespace library {

LibraryReport::LibraryReport(std::string title, LibraryDate generatedOn,
                             CollectionStatistics collection, CirculationStatistics circulation,
                             std::size_t totalMembers, std::size_t activeMembers)
    : title_(std::move(title)),
      generatedOn_(generatedOn),
      collection_(collection),
      circulation_(std::move(circulation)),
      totalMembers_(totalMembers),
      activeMembers_(activeMembers) {
    if (title_.empty()) {
        throw InvalidReportException("Report title must not be empty");
    }
    if (activeMembers_ > totalMembers_) {
        throw InvalidReportException("Active members cannot exceed total members");
    }
}

LibraryReport LibraryReport::generate(std::string title, LibraryDate generatedOn,
                                      const LibraryCatalog& catalog,
                                      const InventoryRegistry& inventory,
                                      const CirculationDesk& desk, const FineLedger& ledger,
                                      const MemberRegistry& members) {
    CollectionStatistics collection = CollectionStatistics::snapshot(catalog, inventory);
    CirculationStatistics circulation =
        CirculationStatistics::snapshot(desk, ledger, generatedOn);
    return LibraryReport(std::move(title), generatedOn, collection, std::move(circulation),
                         members.totalMembers(),
                         members.countByStatus(MemberStatus::Active));
}

double LibraryReport::memberActivityRate() const noexcept {
    if (totalMembers_ == 0) {
        return 0.0;
    }
    return static_cast<double>(activeMembers_) / static_cast<double>(totalMembers_);
}

double LibraryReport::availabilityRate() const noexcept {
    return collection_.availableRate();
}

double LibraryReport::fineCollectionRate() const noexcept {
    return circulation_.fineCollectionRate();
}

bool LibraryReport::isHealthy() const noexcept {
    return availabilityRate() >= constants::kHealthyAvailabilityRate &&
           fineCollectionRate() >= constants::kHealthyFineCollectionRate;
}

std::vector<std::string> LibraryReport::warnings() const {
    std::vector<std::string> messages;
    if (availabilityRate() < constants::kHealthyAvailabilityRate) {
        messages.emplace_back("Low collection availability");
    }
    if (fineCollectionRate() < constants::kHealthyFineCollectionRate) {
        messages.emplace_back("Low fine collection rate");
    }
    return messages;
}

std::string LibraryReport::summary() const {
    std::string result = title_ + " (" + generatedOn_.toString() + ")\n";
    result += collection_.summary() + "\n";
    result += circulation_.summary() + "\n";
    result += "Members: " + std::to_string(activeMembers_) + "/" +
              std::to_string(totalMembers_) + " active\n";
    result += std::string("Status: ") + (isHealthy() ? "Healthy" : "Attention required");
    return result;
}

} // namespace library
