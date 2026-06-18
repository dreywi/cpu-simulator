#include <gtest/gtest.h>
#include "simulator.h"

// ADDI x1,x0,5 ; ADDI x2,x1,3
// x2 зависит от x1 — data hazard
// Ожидаем: x1=5, x2=8
static const std::vector<uint32_t> PROG_HAZARD = {
    0x00500093,  // ADDI x1, x0, 5
    0x00308113,  // ADDI x2, x1, 3
};

TEST(DataHazard, Forwarding_CorrectResult) {
    Config cfg; cfg.hazardStrategy = "forwarding";
    Simulator sim(cfg);
    sim.loadWords(PROG_HAZARD);
    sim.run();
    EXPECT_EQ(sim.registers()[1], 5);
    EXPECT_EQ(sim.registers()[2], 8);
}
TEST(DataHazard, Stall_CorrectResult) {
    Config cfg; cfg.hazardStrategy = "stall";
    Simulator sim(cfg);
    sim.loadWords(PROG_HAZARD);
    sim.run();
    EXPECT_EQ(sim.registers()[2], 8);
}
TEST(DataHazard, Forwarding_FewerCycles) {
    Config cfgF; cfgF.hazardStrategy = "forwarding";
    Simulator simF(cfgF);
    simF.loadWords(PROG_HAZARD);
    simF.run();

    Config cfgS; cfgS.hazardStrategy = "stall";
    Simulator simS(cfgS);
    simS.loadWords(PROG_HAZARD);
    simS.run();

    EXPECT_LE(simF.stats().cycleCount(),
              simS.stats().cycleCount());
}
