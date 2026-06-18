#include "cpu/register_file.h"

RegisterFile::RegisterFile() { regs_.fill(0); }

void RegisterFile::checkIdx(uint8_t idx) const {
    if (idx >= 32)
        throw std::out_of_range(
            "Register index out of range: " + std::to_string(idx));
}

int32_t RegisterFile::read(uint8_t idx) const {
    checkIdx(idx);
    return regs_[idx];
}

void RegisterFile::write(uint8_t idx, int32_t val) {
    checkIdx(idx);
    if (idx != 0) regs_[idx] = val; // x0 нельзя изменить
}

void RegisterFile::reset() { regs_.fill(0); }
