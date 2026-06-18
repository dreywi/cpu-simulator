#include <gtest/gtest.h>
#include "cpu/register_file.h"

class RFTest : public ::testing::Test {
protected:
    RegisterFile rf;
};

TEST_F(RFTest, AllZeroInit) {
    for (int i = 0; i < 32; i++)
        EXPECT_EQ(rf.read(i), 0);
}
TEST_F(RFTest, WriteRead) {
    rf.write(1, 42);
    EXPECT_EQ(rf.read(1), 42);
}
TEST_F(RFTest, x0_AlwaysZero) {
    rf.write(0, 0xDEAD);
    EXPECT_EQ(rf.read(0), 0);
}
TEST_F(RFTest, MaxReg) {
    rf.write(31, INT32_MAX);
    EXPECT_EQ(rf.read(31), INT32_MAX);
}
TEST_F(RFTest, Independence) {
    rf.write(5, 100);
    rf.write(6, 200);
    EXPECT_EQ(rf.read(5), 100);
    EXPECT_EQ(rf.read(6), 200);
}
TEST_F(RFTest, Negative) {
    rf.write(3, -1);
    EXPECT_EQ(rf.read(3), -1);
}
TEST_F(RFTest, ReadOOB_Throws) {
    EXPECT_THROW(rf.read(32), std::out_of_range);
}
TEST_F(RFTest, WriteOOB_Throws) {
    EXPECT_THROW(rf.write(32, 0), std::out_of_range);
}
