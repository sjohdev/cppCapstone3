#include <gtest/gtest.h>

import module1;

TEST(TestSuiteName, TestName) {
    bool result = Helpers::fun1();
    EXPECT_TRUE(result == true);
}
