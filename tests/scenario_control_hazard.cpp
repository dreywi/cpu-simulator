#include <gtest/gtest.h>
#include "simulator.h"

// ADDI x1,x0,1 ; ADDI x2,x0,1 ; BEQ x1,x2,+8 ; ADDI x3,x0,99
// BEQ выполняется (x1==x2), x3 НЕ должен получить 99
static const std::vector<uint32_t> PROG_BRANCH = {
    0x00100093,  // ADDI x1, x0, 1
    0x00100113,  // ADDI x2, x0, 1
    0x00208463,  // BEQ  x1, x2, +8
    0x06300193,  // ADDI x3, x0, 99  <- пропускается
};

class CtrlTest : public ::testing::Test {
protected:
    void SetUp() override {
        sim.loadWords(PROG_BRANCH);
        sim.run();
    }
    Simulator sim;
};

TEST_F(CtrlTest, x3_NotSet) {
    EXPECT_NE(sim.registers()[3], 99);
}
TEST_F(CtrlTest, x1_Equals1) {
    EXPECT_EQ(sim.registers()[1], 1);
}
TEST_F(CtrlTest, x2_Equals1) {
    EXPECT_EQ(sim.registers()[2], 1);
}
TEST_F(CtrlTest, ControlHazard_Fired) {
    EXPECT_GE(sim.stats().controlHazardCount(), 1u);
}
