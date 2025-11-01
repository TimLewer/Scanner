add_executable(malware_scanner_tests
    test.cpp
)

set_target_properties(malware_scanner_tests PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)

# Link malware scanner library and gtest
target_link_libraries(malware_scanner_tests
    PRIVATE
        malware_scanner_lib
        GTest::gmock
)

# Register test with ctest
add_test(
    NAME MalwareScannerTests
    COMMAND malware_scanner_tests
)
