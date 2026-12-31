#include "AcceptanceTests.h"
#include <iostream>
#include <iomanip>

int main() {
    auto& runner = skyfire::tests::AcceptanceTestRunner::instance();
    bool allPassed = runner.runAll();

    const auto& results = runner.results();
    int passed = runner.passedCount();
    int failed = runner.failedCount();

    std::cout << "\n==========================================\n";
    std::cout << "ACCEPTANCE TEST SUMMARY: " << passed << " passed, " << failed << " failed\n";
    std::cout << "==========================================\n";

    for (const auto& r : results) {
        std::cout << std::setw(3) << r.id << " [" << (r.passed ? "PASS" : "FAIL") << "] "
                  << r.name;
        if (!r.message.empty()) std::cout << " - " << r.message;
        std::cout << "\n";
    }

    if (allPassed) {
        std::cout << "\n✓ ALL 106 ACCEPTANCE TESTS PASSED\n";
        return 0;
    } else {
        std::cout << "\n✗ " << failed << " TESTS FAILED\n";
        return 1;
    }
}
