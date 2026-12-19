#pragma once

#include <string>

#include "library/catalog/CatalogItem.h"

namespace library {

class ElectronicResource : public CatalogItem {
public:
    ElectronicResource(int64_t itemId, std::string title, std::shared_ptr<Publisher> publisher,
                       Genre genre, int publicationYear, std::string language,
                       Money replacementPrice, std::string resourceUrl, std::string fileFormat,
                       double sizeMb, int licenseCount);

    [[nodiscard]] const std::string& resourceUrl() const noexcept { return resourceUrl_; }
    [[nodiscard]] const std::string& fileFormat() const noexcept { return fileFormat_; }
    [[nodiscard]] double sizeMb() const noexcept { return sizeMb_; }
    [[nodiscard]] int licenseCount() const noexcept { return licenseCount_; }

    [[nodiscard]] bool isDigital() const noexcept override;
    [[nodiscard]] bool canProvide(int concurrentUses) const noexcept;
    [[nodiscard]] std::string itemType() const override;
    [[nodiscard]] std::string summary() const override;

private:
    std::string resourceUrl_;
    std::string fileFormat_;
    double sizeMb_ = 0.0;
    int licenseCount_ = 0;
};

} // namespace library
