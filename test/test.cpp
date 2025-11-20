#include <gtest/gtest.h>
#include "../include/four.hpp"
#include <stdexcept>

TEST(FourTest, Constructors) {
    Four num1;
    EXPECT_EQ(num1.getSize(), 1);
    
    Four num2(3, '2');
    EXPECT_EQ(num2.getSize(), 3);
    
    Four num3{'1', '2', '3'};
    EXPECT_EQ(num3.getSize(), 3);
    
    Four num4("123");
    EXPECT_EQ(num4.getSize(), 3);
}

TEST(FourTest, CopyMove) {
    Four original("123");
    Four copy(original);
    EXPECT_TRUE(original.equals(copy));
    
    Four moved(std::move(original));
    EXPECT_EQ(moved.getSize(), 3);
}

TEST(FourTest, Arithmetic) {
    Four num1("12");
    Four num2("3");
    
    Four sum = num1.add(num2);
    Four expected_sum("21");
    EXPECT_TRUE(sum.equals(expected_sum));
    
    Four diff = num1.subtract(num2);
    Four expected_diff("3");
    EXPECT_TRUE(diff.equals(expected_diff));
}

TEST(FourTest, EdgeCases) {
    Four num1("10");
    Four num2("1");
    Four result = num1.subtract(num2);
    
    Four expected("3");
    EXPECT_TRUE(result.equals(expected));
}

TEST(FourTest, InvalidInputs) {
    EXPECT_THROW(Four(""), std::invalid_argument);
    
    EXPECT_THROW(Four("124"), std::invalid_argument);
    EXPECT_THROW(Four("abc"), std::invalid_argument);
    
    Four smaller("1");
    Four larger("10");
    EXPECT_THROW(smaller.subtract(larger), std::invalid_argument);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}