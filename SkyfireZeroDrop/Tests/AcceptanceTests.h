#pragma once
#ifndef SKYFIRE_TESTS_ACCEPTANCE_TESTS_H
#define SKYFIRE_TESTS_ACCEPTANCE_TESTS_H

#include <cstdint>
#include <string>
#include <vector>
#include <functional>

namespace skyfire::tests {

/// Acceptance test framework matching §15 (106 items).
/// Each test is a self-contained function returning true on pass.
/// Run via `skyfire_acceptance` console executable.

struct TestResult {
    int id;
    const char* name;
    bool passed;
    std::string message;
};

class AcceptanceTestRunner {
public:
    using TestFn = std::function<TestResult()>;

    static AcceptanceTestRunner& instance() {
        static AcceptanceTestRunner inst;
        return inst;
    }

    void registerTest(int id, const char* name, TestFn fn) {
        m_tests.push_back({id, name, std::move(fn)});
    }

    /// Run all tests. Returns true if all passed.
    bool runAll();

    /// Run a specific test by ID.
    bool runOne(int id);

    const std::vector<TestResult>& results() const { return m_results; }

    int passedCount() const;
    int failedCount() const;

private:
    struct TestEntry { int id; const char* name; TestFn fn; };
    std::vector<TestEntry> m_tests;
    std::vector<TestResult> m_results;
};

// Macro for easy registration
#define REGISTER_ACCEPTANCE_TEST(id, name) \
    namespace { \
        struct TestRegistrar_##id { \
            TestRegistrar_##id() { \
                skyfire::tests::AcceptanceTestRunner::instance().registerTest( \
                    id, name, []() -> skyfire::tests::TestResult { \
                        return runTest_##id(); \
                    }); \
            } \
        } g_registrar_##id; \
        skyfire::tests::TestResult runTest_##id(); \
    } \
    skyfire::tests::TestResult runTest_##id()

} // namespace skyfire::tests
#endif
