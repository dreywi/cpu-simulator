#include <gtest/gtest.h>
#include "cpu/memory.h"

class MemTest : public ::testing::Test {
protected:
    Memory m{64 * 1024};
};

TEST_F(MemTest, InitZero) {
    EXPECT_EQ(m.readByte(0), 0);
}
TEST_F(MemTest, WriteThenReadByte) {
    m.writeByte(0x100, 0xAB);
    EXPECT_EQ(m.readByte(0x100), 0xAB);
}
TEST_F(MemTest, NoSideEffect) {
    m.writeByte(0x100, 0xAB);
    EXPECT_EQ(m.readByte(0x101), 0);
}
TEST_F(MemTest, WordLittleEndian) {
    m.writeWord(0x200, 0xDEADBEEF);
    EXPECT_EQ(m.readByte(0x200), 0xEF);
    EXPECT_EQ(m.readByte(0x201), 0xBE);
    EXPECT_EQ(m.readByte(0x202), 0xAD);
    EXPECT_EQ(m.readByte(0x203), 0xDE);
}
TEST_F(MemTest, WordRoundtrip) {
    m.writeWord(0x200, 0xDEADBEEF);
    EXPECT_EQ(m.readWord(0x200), 0xDEADBEEFu);
}
TEST_F(MemTest, Overwrite) {
    m.writeWord(0x300, 0x1122);
    m.writeWord(0x300, 0xAABB);
    EXPECT_EQ(m.readWord(0x300), 0xAABBu);
}
TEST_F(MemTest, ReadOOB_Throws) {
    EXPECT_THROW(m.readByte(64 * 1024), MemoryAccessError);
}
TEST_F(MemTest, WriteOOB_Throws) {
    EXPECT_THROW(m.writeByte(65536, 1), MemoryAccessError);
}
TEST_F(MemTest, WordBoundary_Throws) {
    EXPECT_THROW(m.writeWord(65533, 1), MemoryAccessError);
}
