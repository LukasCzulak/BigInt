#include <gtest/gtest.h>

#include "BigInt.hpp"

TEST(BigIntTest, EQBasics) {
    BigInt a(2);
    BigInt b(3);

    EXPECT_FALSE(a == b);
    EXPECT_FALSE(b == a);

    a = BigInt(3);

    EXPECT_TRUE(a == b);
    EXPECT_TRUE(b == a);
}

TEST(BigIntTest, EQZeroTests) {
    BigInt number(0);
    BigInt no_arg = BigInt();
    BigInt empty;
    BigInt string_zero("0");
    BigInt string_empty("");

    std::vector<BigInt> v = {number, no_arg, empty, string_zero, string_empty};

    for (const auto& a : v) {
        for (const auto& b : v) {
            EXPECT_TRUE(a == b);
        }
    }
}

TEST(BigIntTest, NEQBasics) {
    BigInt a(2);
    BigInt b("12");

    EXPECT_TRUE(a != b);
    EXPECT_TRUE(b != a);

    b = BigInt(2);

    EXPECT_FALSE(a != b);
    EXPECT_FALSE(b != a);
}

// Note: Since all comparators rely on the <=> operator, I only properly test
// '<'; for the other I only make sure they work

// <
// Less than tests

TEST(BigIntTest, LTBasic) {
    BigInt a(2);
    BigInt b(4);

    EXPECT_TRUE(a < b);
    EXPECT_FALSE(b < a);
    EXPECT_FALSE(a < a);

    BigInt c(2);

    EXPECT_FALSE(a < c);
}

TEST(BigIntTest, LTZeroComparison) {
    BigInt zero(0);
    BigInt one(1);

    EXPECT_FALSE(zero < zero);
    EXPECT_TRUE(zero < one);
    EXPECT_FALSE(one < zero);
}

TEST(BigIntTest, LTDifferentLengths) {
    BigInt l1(9);
    BigInt l2("10");
    BigInt l3("999");
    BigInt l4("1000");

    EXPECT_TRUE(l1 < l2);
    EXPECT_FALSE(l2 < l1);
    EXPECT_TRUE(l3 < l4);
}

TEST(BigIntTest, LTSameLengthComparison) {
    BigInt a("199");
    BigInt b("200");
    EXPECT_TRUE(a < b);

    a = BigInt("129");
    b = BigInt("130");
    EXPECT_TRUE(a < b);

    a = BigInt("123");
    b = BigInt("124");
    EXPECT_TRUE(a < b);

    a = BigInt("124");
    b = BigInt("123");
    EXPECT_FALSE(a < b);

    a = BigInt("1234");
    b = BigInt("1234");
    EXPECT_FALSE(a < b);
}

// <=
// Less than or equal tests

TEST(BigIntTest, LEQBasic) {
    BigInt a("999");
    BigInt b("1000");

    EXPECT_TRUE(a <= b);
    EXPECT_FALSE(b <= a);

    a = BigInt("1000");

    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(b <= a);
}

// >
// Greater then tests

TEST(BigIntTest, GTBasic) {
    BigInt a("1000");
    BigInt b("999");

    EXPECT_TRUE(a > b);
    EXPECT_FALSE(b > a);

    b = BigInt("1000");

    EXPECT_FALSE(a > b);
    EXPECT_FALSE(b > a);
}

// >=
// Greater than or equal tests

TEST(BigIntTest, GEQBasic) {
    BigInt a("1000");
    BigInt b("999");

    EXPECT_TRUE(a >= b);
    EXPECT_FALSE(b >= a);

    b = BigInt("1000");

    EXPECT_TRUE(a >= b);
    EXPECT_TRUE(b >= a);
}