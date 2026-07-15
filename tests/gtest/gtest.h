#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <exception>

namespace testing {

class Test {
public:
    virtual ~Test() = default;
    virtual void SetUp() {}
    virtual void TearDown() {}
    virtual void TestBody() = 0;
};

struct TestInfo {
    std::string test_case_name;
    std::string name;
    Test* (*factory)();
};

inline std::vector<TestInfo>& GetTests() {
    static std::vector<TestInfo> tests;
    return tests;
}

inline void RegisterTest(const std::string& test_case_name, const std::string& name, Test* (*factory)()) {
    GetTests().push_back({test_case_name, name, factory});
}

template <typename T>
Test* TestFactory() {
    return new T();
}

} // namespace testing

#define GTEST_TEST_CLASS_NAME_(test_case_name, test_name) \
  test_case_name##_##test_name##_Test

#define GTEST_TEST_(test_case_name, test_name, parent_class) \
class GTEST_TEST_CLASS_NAME_(test_case_name, test_name) : public parent_class { \
public: \
    void TestBody() override; \
}; \
static bool test_case_name##_##test_name##_registered = []() { \
    ::testing::RegisterTest(#test_case_name, #test_name, &::testing::TestFactory<GTEST_TEST_CLASS_NAME_(test_case_name, test_name)>); \
    return true; \
}(); \
void GTEST_TEST_CLASS_NAME_(test_case_name, test_name)::TestBody()

#define TEST(test_case_name, test_name) \
  GTEST_TEST_(test_case_name, test_name, ::testing::Test)

#define TEST_F(test_fixture, test_name) \
  GTEST_TEST_(test_fixture, test_name, test_fixture)

#define EXPECT_TRUE(cond) \
    do { \
        if (!(cond)) { \
            std::cout << "  [FAIL] " << __FILE__ << ":" << __LINE__ << ": Expected true: " << #cond << "\n"; \
            global_success = false; \
        } \
    } while (0)

#define EXPECT_FALSE(cond) \
    do { \
        if ((cond)) { \
            std::cout << "  [FAIL] " << __FILE__ << ":" << __LINE__ << ": Expected false: " << #cond << "\n"; \
            global_success = false; \
        } \
    } while (0)

#define EXPECT_EQ(a, b) \
    do { \
        if (!((a) == (b))) { \
            std::cout << "  [FAIL] " << __FILE__ << ":" << __LINE__ << ": Expected equality of " << #a << " and " << #b << "\n"; \
            global_success = false; \
        } \
    } while (0)

#define EXPECT_NE(a, b) \
    do { \
        if (((a) == (b))) { \
            std::cout << "  [FAIL] " << __FILE__ << ":" << __LINE__ << ": Expected inequality of " << #a << " and " << #b << "\n"; \
            global_success = false; \
        } \
    } while (0)

#define EXPECT_DOUBLE_EQ(a, b) \
    do { \
        if (std::abs((a) - (b)) > 1e-6) { \
            std::cout << "  [FAIL] " << __FILE__ << ":" << __LINE__ << ": Expected close double values of " << #a << " and " << #b << "\n"; \
            global_success = false; \
        } \
    } while (0)

#define EXPECT_NO_THROW(statement) \
    do { \
        try { \
            statement; \
        } catch (const std::exception& e) { \
            std::cout << "  [FAIL] " << __FILE__ << ":" << __LINE__ << ": Expected no exception, caught: " << e.what() << "\n"; \
            global_success = false; \
        } catch (...) { \
            std::cout << "  [FAIL] " << __FILE__ << ":" << __LINE__ << ": Expected no exception, caught unknown exception\n"; \
            global_success = false; \
        } \
    } while (0)

#define ASSERT_EQ(a, b) EXPECT_EQ(a, b)
#define ASSERT_NE(a, b) EXPECT_NE(a, b)

extern bool global_success;
