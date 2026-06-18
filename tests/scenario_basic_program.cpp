#include <gtest/gtest.h>
#include "simulator.h"

// ADDI x1,x0,5 ; ADDI x2,x0,3 ; ADD x3,x1,x2
// Ожидаем: x1=5, x2=3, x3=8
static const std::vector<uint32_t> PROG = {
    0x00500093,  // ADDI x1, x0, 5
    0x00300113,  // ADDI x2, x0, 3
    0x002081B3,  // ADD  x3, x1, x2
};

class BasicTest : public ::testing::Test {
protected:
    void SetUp() override { sim.loadWords(PROG); }
    Simulator sim;
};

TEST_F(BasicTest, x1_Equals5) {
    sim.run();
    EXPECT_EQ(sim.registers()[1], 5);
}
TEST_F(BasicTest, x2_Equals3) {
    sim.run();
    EXPECT_EQ(sim.registers()[2], 3);
}
TEST_F(BasicTest, x3_Equals8) {
    sim.run();
    EXPECT_EQ(sim.registers()[3], 8);
}
TEST_F(BasicTest, x0_StillZero) {
    sim.run();
    EXPECT_EQ(sim.registers()[0], 0);
}
TEST_F(BasicTest, InstrCount_3) {
    sim.run();
    EXPECT_EQ(sim.stats().instrCount(), 3);
}
TEST_F(BasicTest, Done_AfterRun) {
    sim.run();
    EXPECT_TRUE(sim.done());
}
