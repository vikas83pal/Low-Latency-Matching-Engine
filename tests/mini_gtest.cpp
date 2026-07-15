#include "gtest/gtest.h"

bool global_success = true;

int main() {
    auto& tests = testing::GetTests();
    std::cout << "[==========] Running " << tests.size() << " tests.\n";
    
    size_t passed = 0;
    for (auto& info : tests) {
        std::cout << "[ RUN      ] " << info.test_case_name << "." << info.name << "\n";
        
        // Intercept local success
        bool prev_status = global_success;
        global_success = true;
        
        try {
            testing::Test* test = info.factory();
            test->SetUp();
            test->TestBody();
            test->TearDown();
            delete test;
        } catch (const std::exception& e) {
            std::cout << "  [EXCEPTION] Caught exception: " << e.what() << "\n";
            global_success = false;
        } catch (...) {
            std::cout << "  [EXCEPTION] Caught unknown exception\n";
            global_success = false;
        }
        
        if (global_success) {
            std::cout << "[       OK ] " << info.test_case_name << "." << info.name << "\n";
            passed++;
        } else {
            std::cout << "[  FAILED  ] " << info.test_case_name << "." << info.name << "\n";
        }
        
        // Aggregate global success
        global_success = prev_status && global_success;
    }
    
    std::cout << "[==========] " << tests.size() << " tests ran.\n";
    std::cout << "[  PASSED  ] " << passed << " tests.\n";
    if (passed < tests.size()) {
        std::cout << "[  FAILED  ] " << (tests.size() - passed) << " tests.\n";
        return 1;
    }
    return 0;
}
