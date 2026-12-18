add_executable(generic_tests
    BubbleSortTest.cpp
    PatienceSortTest.cpp
    GraphTest.cpp
    GraphIteratorTest.cpp
)

target_link_libraries(generic_tests
    PRIVATE
        generic_lib
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(generic_tests)
