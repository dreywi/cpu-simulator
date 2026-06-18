#include <gtest/gtest.h>
#include "cpu/alu.h"

class ALUTest : public ::testing::Test {
protected:
    ALU alu;
};

TEST_F(ALUTest, Add_Normal)        { EXPECT_EQ(alu.add(3, 4), 7); }
TEST_F(ALUTest, Add_Negative)      { EXPECT_EQ(alu.add(10, -3), 7); }
TEST_F(ALUTest, Add_BothNeg)       { EXPECT_EQ(alu.add(-5, -5), -10); }
TEST_F(ALUTest, Add_Zero)          { EXPECT_EQ(alu.add(0, 42), 42); }
TEST_F(ALUTest, Add_Overflow)      { EXPECT_EQ(alu.add(INT32_MAX, 1), INT32_MIN); }
TEST_F(ALUTest, Add_BothZero)      { EXPECT_EQ(alu.add(0, 0), 0); }
TEST_F(ALUTest, Add_FlagZero)      { alu.add(5,-5); EXPECT_TRUE(alu.flags().zero); }

TEST_F(ALUTest, Sub_Normal)        { EXPECT_EQ(alu.sub(10, 3), 7); }
TEST_F(ALUTest, Sub_Negative)      { EXPECT_EQ(alu.sub(3, 10), -7); }
TEST_F(ALUTest, Sub_Same)          { EXPECT_EQ(alu.sub(5, 5), 0); }
TEST_F(ALUTest, Sub_FromZero)      { EXPECT_EQ(alu.sub(0, 5), -5); }
TEST_F(ALUTest, Sub_Underflow)     { EXPECT_EQ(alu.sub(INT32_MIN, 1), INT32_MAX); }

TEST_F(ALUTest, Mul_Normal)        { EXPECT_EQ(alu.mul(6, 7), 42); }
TEST_F(ALUTest, Mul_ByZero)        { EXPECT_EQ(alu.mul(999, 0), 0); }
TEST_F(ALUTest, Mul_ByOne)         { EXPECT_EQ(alu.mul(17, 1), 17); }
TEST_F(ALUTest, Mul_BothNeg)       { EXPECT_EQ(alu.mul(-3, -4), 12); }
TEST_F(ALUTest, Mul_Mixed)         { EXPECT_EQ(alu.mul(5, -2), -10); }

TEST_F(ALUTest, Div_Normal)        { EXPECT_EQ(alu.div(10, 2), 5); }
TEST_F(ALUTest, Div_Truncate)      { EXPECT_EQ(alu.div(7, 2), 3); }
TEST_F(ALUTest, Div_ByOne)         { EXPECT_EQ(alu.div(42, 1), 42); }
TEST_F(ALUTest, Div_Negative)      { EXPECT_EQ(alu.div(-10, 2), -5); }
TEST_F(ALUTest, Div_ByZero_Throws) {
    EXPECT_THROW(alu.div(5, 0), std::domain_error);
}

TEST_F(ALUTest, And_Mask)          { EXPECT_EQ(alu.and_(0xFF, 0x0F), 0x0F); }
TEST_F(ALUTest, And_Zero)          { EXPECT_EQ(alu.and_(0xAB, 0), 0); }
TEST_F(ALUTest, Or_Combine)        { EXPECT_EQ(alu.or_(0xF0, 0x0F), 0xFF); }
TEST_F(ALUTest, Xor_Same)          { EXPECT_EQ(alu.xor_(0xAB, 0xAB), 0); }
TEST_F(ALUTest, Sll_By2)           { EXPECT_EQ(alu.sll(1, 2), 4); }
TEST_F(ALUTest, Srl_By1)           { EXPECT_EQ(alu.srl(8, 1), 4); }
TEST_F(ALUTest, Slt_True)          { EXPECT_EQ(alu.slt(-1, 0), 1); }
TEST_F(ALUTest, Slt_False)         { EXPECT_EQ(alu.slt(5, 3), 0); }
