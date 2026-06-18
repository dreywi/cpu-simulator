#pragma once
#include <array>
#include <cstdint>
#include <stdexcept>

class RegisterFile {
public:
    RegisterFile();

    int32_t read (uint8_t idx) const;
    void    write(uint8_t idx, int32_t val);
    void    reset();

    const std::array<int32_t, 32>& all() const { return regs_; }

private:
    std::array<int32_t, 32> regs_{};
    void checkIdx(uint8_t idx) const;
};
