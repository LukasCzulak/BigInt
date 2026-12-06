#include <gtest/gtest.h>

#include "BigInt.hpp"

TEST(BigIntTest, BasicSubtraction) {
    BigInt a(5);
    BigInt b(3);
    BigInt res = a - b;
    EXPECT_EQ(res.toInt(), 2);
}

TEST(BigIntTest, ErrorSubtraction) {
    BigInt a(3);
    BigInt b(5);
    EXPECT_THROW(a - b, std::runtime_error);

    a = BigInt(0);
    b = BigInt(1);
    EXPECT_THROW(a - b, std::runtime_error);

    a = BigInt("999");
    b = BigInt("1000");
    EXPECT_THROW(a - b, std::runtime_error);

    a = BigInt("1234");
    b = BigInt("1235");
    EXPECT_THROW(a - b, std::runtime_error);

    a = BigInt("1234");
    b = BigInt("2234");
    EXPECT_THROW(a - b, std::runtime_error);
}

TEST(BigIntTest, CascadeSubtraction) {
    BigInt res = BigInt("1000") - BigInt("999");
    EXPECT_EQ(res.toString(), "1");

    res = BigInt("1000") - BigInt("1");
    EXPECT_EQ(res.toString(), "999");

    res = BigInt("1000") - BigInt("1000");
    EXPECT_EQ(res.toString(), "0");
}

TEST(BigIntTest, SubZero) {
    BigInt a(0);
    BigInt b(0);
    BigInt res = a - b;
    EXPECT_EQ(res.toString(), "0");
    EXPECT_TRUE(res.is_zero());

    BigInt c = BigInt("12345") - BigInt(0);
    EXPECT_EQ(c.toString(), "12345");
}

TEST(BigIntTest, BorrowTest) {
    BigInt a("1005");
    BigInt b(9);
    BigInt res = a - b;
    EXPECT_EQ(res.toString(), "996");

    a = BigInt("12345");
    b = BigInt("68");
    res = a - b;
    EXPECT_EQ(res.toString(), "12277");

    a = BigInt("1020");
    b = BigInt("15");
    res = a - b;
    EXPECT_EQ(res.toString(), "1005");

    a = BigInt("403");
    b = BigInt("105");
    res = a - b;
    EXPECT_EQ(res.toString(), "298");
}
