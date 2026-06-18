#pragma once
#include "common.h"
#include <cstdint>
#include <vector>

class Memory {
public:
    explicit Memory(uint32_t size);

    uint8_t  readByte (uint32_t addr) const;
    int8_t   readByteS(uint32_t addr) const;
    uint32_t readWord (uint32_t addr) const;

    void writeByte(uint32_t addr, uint8_t  val);
    void writeWord(uint32_t addr, uint32_t val);

    void load(const std::vector<uint8_t>& data, uint32_t offset = 0);

    uint32_t size() const { return static_cast<uint32_t>(data_.size()); }
    void     reset();

private:
    std::vector<uint8_t> data_;

    void checkAddr(uint32_t addr, uint32_t bytes = 1) const;
};
