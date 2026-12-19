#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "library/analytics/CirculationStatistics.h"
#include "library/analytics/CollectionStatistics.h"
#include "library/core/LibraryDate.h"

namespace library {

class LibraryCatalog;
class InventoryRegistry;
class CirculationDesk;
class FineLedger;
class MemberRegistry;

class LibraryReport {
public:
    LibraryReport(std::string title, LibraryDate generatedOn, CollectionStatistics collection,
                  CirculationStatistics circulation, std::size_t totalMembers,
                  std::size_t activeMembers);

    [[nodiscard]] static LibraryReport generate(
        std::string title, LibraryDate generatedOn, const LibraryCatalog& catalog,
        const InventoryRegistry& inventory, const CirculationDesk& desk, const FineLedger& ledger,
        const MemberRegistry& members);

    [[nodiscard]] const std::string& title() const noexcept { return title_; }
    [[nodiscard]] const LibraryDate& generatedOn() const noexcept { return generatedOn_; }
    [[nodiscard]] const CollectionStatistics& collection() const noexcept { return collection_; }
    [[nodiscard]] const CirculationStatistics& circulation() const noexcept { return circulation_; }
    [[nodiscard]] std::size_t totalMembers() const noexcept { return totalMembers_; }
    [[nodiscard]] std::size_t activeMembers() const noexcept { return activeMembers_; }

    [[nodiscard]] double memberActivityRate() const noexcept;
    [[nodiscard]] double availabilityRate() const noexcept;
    [[nodiscard]] double fineCollectionRate() const noexcept;
    [[nodiscard]] bool isHealthy() const noexcept;
    [[nodiscard]] std::vector<std::string> warnings() const;
    [[nodiscard]] std::string summary() const;

private:
    std::string title_;
    LibraryDate generatedOn_;
    CollectionStatistics collection_;
    CirculationStatistics circulation_;
    std::size_t totalMembers_ = 0;
    std::size_t activeMembers_ = 0;
};

} // namespace library
