#pragma once

#include <cstdint>
#include <iostream>
#include <string>

#include "library/core/LibraryDate.h"
#include "library/service/Library.h"

namespace library::cli {

class CliApplication {
public:
    explicit CliApplication(std::istream& input = std::cin, std::ostream& output = std::cout);
    int run();

private:
    void printMainMenu() const;
    void runCatalogMenu();
    void runInventoryMenu();
    void runMembersMenu();
    void runCirculationMenu();
    void runFinesMenu();
    void runReservationsMenu();
    void runStaffMenu();
    void runReviewsMenu();
    void runAcquisitionsMenu();
    void runNotificationsMenu();
    void runAnalyticsMenu();

    void addBook();
    void showCatalog() const;
    void searchCatalog();
    void removeCatalogItem();

    void addCopy();
    void showInventory() const;
    void sendCopyToRepair();

    void registerMember();
    void showMembers() const;
    void suspendMember();
    void reinstateMember();

    void checkoutHome();
    void checkoutReadingRoom();
    void renewLoan();
    void returnLoan();
    void showActiveLoans() const;

    void showFines() const;
    void payFine();
    void showPayments() const;

    void createReservation();
    void markReservationReady();
    void cancelReservation();
    void showReservations() const;

    void hireStaff();
    void showStaff() const;
    void deactivateStaff();

    void submitReview();
    void showReviewsForItem();

    void createAcquisition();
    void showAcquisitions() const;
    void approveAcquisition();
    void markAcquisitionOrdered();
    void receiveAcquisition();
    void rejectAcquisition();

    void showNotifications() const;
    void showUnreadNotifications();
    void notifyDueSoonLoans();
    void notifyOverdueLoans();
    void markNotificationsRead();

    void buildReport();
    void showEvents() const;

    void loadDemoData();

    [[nodiscard]] int64_t nextItemId() const;
    [[nodiscard]] int64_t nextCopyId() const;
    [[nodiscard]] int64_t nextMemberId() const;
    [[nodiscard]] int64_t nextStaffId() const;

    std::string promptLine(const std::string& label, const std::string& defaultValue = "");
    int promptInt(const std::string& label, int defaultValue);
    int64_t promptInt64(const std::string& label, int64_t defaultValue);
    double promptDouble(const std::string& label, double defaultValue);
    LibraryDate promptDate(const std::string& label, const LibraryDate& defaultValue);

    std::istream& input_;
    std::ostream& output_;
    Library library_;
    bool inputClosed_ = false;
};

} // namespace library::cli
