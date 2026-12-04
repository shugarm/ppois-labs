#include <iostream>

#include "test_framework.hpp"

int main() {
    int failed = 0;
    for (const auto& testCase : testing::registry()) {
        try {
            testCase.body();
        } catch (const std::exception& error) {
            ++failed;
            std::cout << "[FAIL] " << testCase.name << ": " << error.what() << "\n";
        }
    }
    std::cout << testing::registry().size() - failed << "/" << testing::registry().size() << " tests passed\n";
    return failed == 0 ? 0 : 1;
}
