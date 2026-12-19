add_executable(library_tests
    CoreTest.cpp
    CatalogTest.cpp
    InventoryTest.cpp
    MembersTest.cpp
    CirculationTest.cpp
    EngagementTest.cpp
    AnalyticsTest.cpp
    StaffTest.cpp
    ServiceTest.cpp
)

target_link_libraries(library_tests
    PRIVATE
        library_domain
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(library_tests)
