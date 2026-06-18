#include "cpu/memory.h"
#include <algorithm>

Memory::Memory(uint32_t size) : data_(size, 0) {}

void Memory::checkAddr(uint32_t addr, uint32_t bytes) const {
    if (static_cast<uint64_t>(addr) + bytes > data_.size())
        throw MemoryAccessError(addr);
}

uint8_t Memory::readByte(uint32_t addr) const {
    checkAddr(addr, 1);
    return data_[addr];
}

int8_t Memory::readByteS(uint32_t addr) const {
    return static_cast<int8_t>(readByte(addr));
}

uint32_t Memory::readWord(uint32_t addr) const {
    checkAddr(addr, 4);
    return  static_cast<uint32_t>(data_[addr])
        | (static_cast<uint32_t>(data_[addr+1]) << 8)
        | (static_cast<uint32_t>(data_[addr+2]) << 16)
        | (static_cast<uint32_t>(data_[addr+3]) << 24);
}

void Memory::writeByte(uint32_t addr, uint8_t val) {
    checkAddr(addr, 1);
    data_[addr] = val;
}

void Memory::writeWord(uint32_t addr, uint32_t val) {
    checkAddr(addr, 4);
    data_[addr]   =  val        & 0xFF;
    data_[addr+1] = (val >>  8) & 0xFF;
    data_[addr+2] = (val >> 16) & 0xFF;
    data_[addr+3] = (val >> 24) & 0xFF;
}

void Memory::load(const std::vector<uint8_t>& bytes, uint32_t offset) {
    checkAddr(offset, static_cast<uint32_t>(bytes.size()));
    std::copy(bytes.begin(), bytes.end(), data_.begin() + offset);
}

void Memory::reset() {
    std::fill(data_.begin(), data_.end(), 0);
}
