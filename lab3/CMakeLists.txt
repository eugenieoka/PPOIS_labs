cmake_minimum_required(VERSION 3.16)
project(lab3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_library(library_domain STATIC
    src/Enums.cpp
    src/core/Address.cpp
    src/core/ContactInfo.cpp
    src/core/ISBN.cpp
    src/core/LibraryDate.cpp
    src/core/Money.cpp
    src/core/PersonName.cpp
    src/catalog/Author.cpp
    src/catalog/Publisher.cpp
    src/catalog/Genre.cpp
    src/catalog/CatalogItem.cpp
    src/catalog/Book.cpp
    src/catalog/RareBook.cpp
    src/catalog/AudioBook.cpp
    src/catalog/Periodical.cpp
    src/catalog/ElectronicResource.cpp
    src/catalog/SearchCriteria.cpp
    src/catalog/LibraryCatalog.cpp
    src/inventory/BookCopy.cpp
    src/inventory/Shelf.cpp
    src/inventory/Bookcase.cpp
    src/inventory/LibraryHall.cpp
    src/inventory/InventoryRegistry.cpp
    src/inventory/DamageReport.cpp
    src/inventory/RestorationJob.cpp
    src/members/LibraryCard.cpp
    src/members/Member.cpp
    src/members/AdultMember.cpp
    src/members/StudentMember.cpp
    src/members/ChildMember.cpp
    src/members/MemberRegistry.cpp
    src/members/Reservation.cpp
    src/members/ReservationQueue.cpp
    src/circulation/FineSchedule.cpp
    src/circulation/Loan.cpp
    src/circulation/HomeLoan.cpp
    src/circulation/ReadingRoomLoan.cpp
    src/circulation/InterlibraryLoan.cpp
    src/circulation/Fine.cpp
    src/circulation/FeePayment.cpp
    src/circulation/FineLedger.cpp
    src/circulation/CirculationDesk.cpp
    src/engagement/Notification.cpp
    src/engagement/NotificationService.cpp
    src/engagement/BookReview.cpp
    src/engagement/ReviewCollector.cpp
    src/engagement/AcquisitionRequest.cpp
    src/engagement/AcquisitionsDesk.cpp
    src/analytics/LibraryEvent.cpp
    src/analytics/EventLog.cpp
    src/analytics/CirculationStatistics.cpp
    src/analytics/CollectionStatistics.cpp
    src/analytics/LibraryReport.cpp
    src/staff/Librarian.cpp
    src/staff/Cataloguer.cpp
    src/staff/CirculationLibrarian.cpp
    src/staff/ChiefLibrarian.cpp
    src/staff/StaffDirectory.cpp
    src/service/Library.cpp
)

target_include_directories(library_domain
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(library_domain PRIVATE -Wall -Wextra -Wpedantic)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cli/main.cpp")
    add_executable(library_cli
        cli/main.cpp
        cli/CliApplication.cpp
    )
    target_link_libraries(library_cli PRIVATE library_domain)
endif()

add_subdirectory(tests)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(library_domain PRIVATE --coverage -O0 -g)
    target_link_options(library_domain PUBLIC --coverage)
endif()
