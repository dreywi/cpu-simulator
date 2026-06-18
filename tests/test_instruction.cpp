#include <gtest/gtest.h>
#include "cpu/instruction.h"

// ADD  x1, x2, x3  (R-type)
constexpr uint32_t RAW_ADD  = 0x003100B3;
// ADDI x1, x2, 10  (I-type)
constexpr uint32_t RAW_ADDI = 0x00A10093;
// SW   x3, 0(x2)   (S-type)
constexpr uint32_t RAW_SW   = 0x00312023;
// BEQ  x1, x2, +8  (B-type)
constexpr uint32_t RAW_BEQ  = 0x00208463;
// LUI  x1, 1       (U-type)
constexpr uint32_t RAW_LUI  = 0x000010B7;
// JAL  x1, +4      (J-type)
constexpr uint32_t RAW_JAL  = 0x004000EF;

TEST(InstrTest, R_Type) {
    auto d = DecodedInstr::decode(RAW_ADD, 0);
    EXPECT_EQ(d.type,   InstrType::R);
    EXPECT_EQ(d.opcode, Opcode::ADD);
}
TEST(InstrTest, I_Type) {
    auto d = DecodedInstr::decode(RAW_ADDI, 0);
    EXPECT_EQ(d.type,   InstrType::I);
    EXPECT_EQ(d.opcode, Opcode::ADDI);
}
TEST(InstrTest, S_Type) {
    auto d = DecodedInstr::decode(RAW_SW, 0);
    EXPECT_TRUE(d.isStore());
}
TEST(InstrTest, B_Type) {
    auto d = DecodedInstr::decode(RAW_BEQ, 0);
    EXPECT_TRUE(d.isBranch());
}
TEST(InstrTest, U_Type) {
    auto d = DecodedInstr::decode(RAW_LUI, 0);
    EXPECT_EQ(d.opcode, Opcode::LUI);
}
TEST(InstrTest, J_Type) {
    auto d = DecodedInstr::decode(RAW_JAL, 0);
    EXPECT_TRUE(d.isJump());
}
TEST(InstrTest, R_Fields) {
    auto d = DecodedInstr::decode(RAW_ADD, 0);
    EXPECT_EQ(d.rd,  1);
    EXPECT_EQ(d.rs1, 2);
    EXPECT_EQ(d.rs2, 3);
}
TEST(InstrTest, ADDI_Imm) {
    auto d = DecodedInstr::decode(RAW_ADDI, 0);
    EXPECT_EQ(d.imm, 10);
}
TEST(InstrTest, NOP) {
    auto n = DecodedInstr::nop(0x100);
    EXPECT_TRUE(n.valid);
    EXPECT_EQ(n.type, InstrType::NOP);
}
