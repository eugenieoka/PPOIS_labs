#include "TestHelpers.h"

#include <gtest/gtest.h>

#include <memory>

#include "library/Enums.h"
#include "library/analytics/CirculationStatistics.h"
#include "library/analytics/CollectionStatistics.h"
#include "library/analytics/LibraryReport.h"
#include "library/catalog/LibraryCatalog.h"
#include "library/circulation/CirculationDesk.h"
#include "library/circulation/FineLedger.h"
#include "library/engagement/AcquisitionsDesk.h"
#include "library/exceptions/AcquisitionException.h"
#include "library/exceptions/InvalidStaffDataException.h"
#include "library/exceptions/StaffNotFoundException.h"
#include "library/inventory/InventoryRegistry.h"
#include "library/staff/Cataloguer.h"
#include "library/staff/ChiefLibrarian.h"
#include "library/staff/CirculationLibrarian.h"
#include "library/staff/StaffDirectory.h"

namespace {

using namespace library;
using namespace library::test;

TEST(LibrarianTest, HandlesActivationAndContactInfo) {
    const auto value = cataloguer(1);

    EXPECT_EQ(value->staffId(), 1);
    EXPECT_EQ(value->name().fullName(), "Anna Smirnova");
    EXPECT_EQ(value->contact().email(), "anna@example.com");
    EXPECT_EQ(value->hireDate().toString(), "15.11.2026");
    EXPECT_TRUE(value->isActive());
    EXPECT_EQ(value->roleName(), "Cataloguer");
    EXPECT_EQ(value->contactLabel(), "Anna Smirnova <anna@example.com>");

    value->deactivate();
    EXPECT_FALSE(value->isActive());
    EXPECT_THROW(value->deactivate(), InvalidStaffDataException);
    value->activate();
    EXPECT_TRUE(value->isActive());
    EXPECT_THROW(value->activate(), InvalidStaffDataException);
    EXPECT_THROW(Cataloguer(0, personName(), contact(), date()), InvalidStaffDataException);
}

TEST(CataloguerTest, ManagesCatalogItemsAndCopies) {
    const auto staff = cataloguer();
    LibraryCatalog catalog;
    InventoryRegistry registry;
    const auto item = book(1);
    const auto copy = bookCopy(1, 1, "INV-1");

    EXPECT_EQ(staff->roleName(), "Cataloguer");
    EXPECT_EQ(staff->cataloguedCount(), 0);

    staff->addCatalogItem(catalog, item);
    EXPECT_EQ(catalog.totalItems(), 1U);
    EXPECT_EQ(staff->cataloguedCount(), 1);

    staff->registerCopy(registry, copy);
    EXPECT_EQ(registry.totalCopies(), 1U);
    EXPECT_EQ(staff->cataloguedCount(), 2);

    staff->removeCatalogItem(catalog, 1);
    EXPECT_EQ(catalog.totalItems(), 0U);
    EXPECT_EQ(staff->cataloguedCount(), 3);

    staff->deactivate();
    EXPECT_THROW(staff->addCatalogItem(catalog, book(2)), InvalidStaffDataException);
    EXPECT_THROW(staff->removeCatalogItem(catalog, 1), InvalidStaffDataException);
    EXPECT_THROW(staff->registerCopy(registry, bookCopy(2, 1, "INV-2")),
                 InvalidStaffDataException);
    EXPECT_EQ(staff->cataloguedCount(), 3);
}

TEST(CirculationLibrarianTest, ProcessesCheckoutReturnAndFinePayment) {
    const auto staff = circulationLibrarian(2, "D-1");
    EXPECT_EQ(staff->roleName(), "CirculationLibrarian");
    EXPECT_EQ(staff->deskNumber(), "D-1");
    EXPECT_EQ(staff->processedOperations(), 0);
    EXPECT_THROW(CirculationLibrarian(2, personName(), contact(), date(), ""),
                 InvalidStaffDataException);

    InventoryRegistry inventory;
    auto copy = bookCopy(1, 1, "INV-1");
    inventory.registerCopy(copy);
    auto member = adultMember(1);
    CirculationDesk desk(inventory);

    const auto loan = staff->checkoutFor(desk, copy, member, date(1, 11, 2026));
    ASSERT_NE(loan, nullptr);
    EXPECT_EQ(loan->loanId(), 1);
    EXPECT_EQ(copy->status(), CopyStatus::OnLoan);
    EXPECT_EQ(staff->processedOperations(), 1);

    staff->acceptReturnFor(desk, 1, date(10, 11, 2026));
    EXPECT_EQ(copy->status(), CopyStatus::Available);
    EXPECT_EQ(desk.findLoan(1)->status(), LoanStatus::Returned);
    EXPECT_EQ(staff->processedOperations(), 2);

    FineLedger ledger;
    const auto fine = ledger.issueFine(1, 1, money(100.0), date(10, 11, 2026));
    ASSERT_NE(fine, nullptr);
    const auto payment = staff->collectFine(ledger, 1, money(100.0), PaymentMethod::Card,
                                            date(10, 11, 2026));
    ASSERT_NE(payment, nullptr);
    EXPECT_EQ(payment->status(), PaymentStatus::Completed);
    EXPECT_EQ(ledger.totalCollected().amount(), 100.0);
    EXPECT_EQ(staff->processedOperations(), 3);

    staff->deactivate();
    EXPECT_THROW(staff->checkoutFor(desk, copy, member, date()), InvalidStaffDataException);
    EXPECT_THROW(staff->acceptReturnFor(desk, 1, date()), InvalidStaffDataException);
    EXPECT_THROW(staff->collectFine(ledger, 1, money(100.0), PaymentMethod::Cash, date()),
                 InvalidStaffDataException);
    EXPECT_EQ(staff->processedOperations(), 3);
}

TEST(ChiefLibrarianTest, ApprovesRequestsUpdatesDepartmentAndReviewsReport) {
    const auto chief = chiefLibrarian(3, "Acquisitions");
    EXPECT_EQ(chief->roleName(), "ChiefLibrarian");
    EXPECT_EQ(chief->department(), "Acquisitions");
    EXPECT_EQ(chief->approvedRequests(), 0);
    EXPECT_THROW(ChiefLibrarian(3, personName(), contact(), date(), ""),
                 InvalidStaffDataException);

    AcquisitionsDesk desk;
    const auto firstRequest = desk.submitRequest("Book A", "Author", "Publisher", 1, money(50.0),
                                                 1, date(1, 11, 2026));
    const auto secondRequest = desk.submitRequest("Book B", "Author", "Publisher", 1,
                                                  money(50.0), 1, date(1, 11, 2026));
    ASSERT_NE(secondRequest, nullptr);

    EXPECT_EQ(chief->approveAcquisition(desk, 1), firstRequest);
    EXPECT_EQ(firstRequest->status(), AcquisitionStatus::Approved);
    EXPECT_EQ(chief->approvedRequests(), 1);
    EXPECT_THROW(chief->approveAcquisition(desk, 1), AcquisitionException);
    EXPECT_THROW(chief->approveAcquisition(desk, 99), AcquisitionException);
    EXPECT_EQ(chief->approvedRequests(), 1);

    chief->updateDepartment("Collection Development");
    EXPECT_EQ(chief->department(), "Collection Development");
    EXPECT_THROW(chief->updateDepartment(""), InvalidStaffDataException);
    EXPECT_EQ(chief->department(), "Collection Development");

    const CollectionStatistics healthyCollection(1, 10, 9, 1, 0, 0, 0);
    const CirculationStatistics healthyCirculation(0, 0, 0, 0, 0, 0, money(0.0), money(0.0));
    const LibraryReport healthyReport("Healthy", date(), healthyCollection, healthyCirculation,
                                      1, 1);
    EXPECT_EQ(chief->reviewReport(healthyReport), "Collection and fines are healthy");

    const CollectionStatistics unhealthyCollection(1, 2, 1, 1, 0, 0, 0);
    const CirculationStatistics unhealthyCirculation(1, 1, 0, 0, 0, 1, money(50.0), money(50.0));
    const LibraryReport unhealthyReport("Unhealthy", date(), unhealthyCollection,
                                        unhealthyCirculation, 1, 1);
    EXPECT_EQ(chief->reviewReport(unhealthyReport), "Attention required");

    chief->deactivate();
    EXPECT_THROW(chief->approveAcquisition(desk, 2), InvalidStaffDataException);
    EXPECT_EQ(chief->approvedRequests(), 1);
}

TEST(StaffDirectoryTest, HiresFindsFiltersAndDeactivatesStaff) {
    StaffDirectory directory;
    const auto catalogueStaff = cataloguer(1);
    const auto deskStaff = circulationLibrarian(2, "D-1");
    const auto chief = chiefLibrarian(3, "Acquisitions");

    EXPECT_EQ(directory.totalStaff(), 0U);
    EXPECT_TRUE(directory.librarians().empty());
    EXPECT_THROW(directory.hire(nullptr), InvalidStaffDataException);

    directory.hire(catalogueStaff);
    directory.hire(deskStaff);
    directory.hire(chief);
    EXPECT_EQ(directory.totalStaff(), 3U);
    EXPECT_EQ(directory.librarians().size(), 3U);
    EXPECT_THROW(directory.hire(cataloguer(1)), InvalidStaffDataException);

    EXPECT_EQ(directory.findById(2), deskStaff);
    EXPECT_THROW(static_cast<void>(directory.findById(99)), StaffNotFoundException);

    const auto cataloguers = directory.findByRole("Cataloguer");
    ASSERT_EQ(cataloguers.size(), 1U);
    EXPECT_EQ(cataloguers.front(), catalogueStaff);
    EXPECT_TRUE(directory.findByRole("Unknown").empty());
    EXPECT_EQ(directory.findByRole("ChiefLibrarian").size(), 1U);
    EXPECT_EQ(directory.activeStaff().size(), 3U);

    directory.deactivate(2);
    EXPECT_FALSE(deskStaff->isActive());
    EXPECT_EQ(directory.activeStaff().size(), 2U);
    EXPECT_THROW(directory.deactivate(99), StaffNotFoundException);
    EXPECT_THROW(directory.deactivate(2), InvalidStaffDataException);

    directory.clear();
    EXPECT_EQ(directory.totalStaff(), 0U);
    EXPECT_THROW(static_cast<void>(directory.findById(1)), StaffNotFoundException);
}

} // namespace
