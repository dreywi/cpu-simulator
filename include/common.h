#pragma once
#include <cstdint>
#include <stdexcept>
#include <string>

// Типы инструкций процессора
enum class InstrType { R, I, S, B, U, J, NOP };

// Мнемоники операций (что умеет АЛУ)
enum class Opcode {
    ADD, SUB, AND, OR, XOR, SLL, SRL, SRA, SLT,
    ADDI, ANDI, ORI, XORI, SLTI, SLLI, SRLI,
    LW, LB, LBU, JALR, SW, SB,
    BEQ, BNE, BLT, BGE, BLTU, BGEU,
    LUI, AUIPC, JAL,
    NOP, HALT
};

// Что делать при конфликте в конвейере
enum class HazardAction { NONE, STALL, FLUSH, FORWARD_EX, FORWARD_MEM };

// Ошибки
struct UnknownOpcodeError : std::runtime_error {
    explicit UnknownOpcodeError(uint8_t op)
        : std::runtime_error("Unknown opcode: 0x" + std::to_string(op)) {}
};

struct MemoryAccessError : std::out_of_range {
    explicit MemoryAccessError(uint32_t addr)
        : std::out_of_range("Memory out of bounds: 0x" + std::to_string(addr)) {}
};
