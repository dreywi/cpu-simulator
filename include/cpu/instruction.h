#pragma once
#include "common.h"
#include <cstdint>
#include <string>

struct DecodedInstr {
    InstrType type   = InstrType::NOP;
    Opcode    opcode = Opcode::NOP;

    uint8_t rd  = 0;   // регистр-назначение
    uint8_t rs1 = 0;   // первый операнд
    uint8_t rs2 = 0;   // второй операнд
    int32_t imm = 0;   // число (immediate)

    uint32_t pc    = 0;
    bool     valid = false;

    bool isLoad()   const;
    bool isStore()  const;
    bool isBranch() const;
    bool isJump()   const;
    bool writesRd() const;

    std::string mnemonic() const;

    // Фабричный метод: декодирует 32-битное слово в инструкцию
    static DecodedInstr decode(uint32_t raw, uint32_t pc);
    static DecodedInstr nop(uint32_t pc = 0);

private:
    static DecodedInstr decodeR(uint32_t raw, uint32_t pc);
    static DecodedInstr decodeI(uint32_t raw, uint32_t pc);
    static DecodedInstr decodeS(uint32_t raw, uint32_t pc);
    static DecodedInstr decodeB(uint32_t raw, uint32_t pc);
    static DecodedInstr decodeU(uint32_t raw, uint32_t pc);
    static DecodedInstr decodeJ(uint32_t raw, uint32_t pc);

    static int32_t signExtend(uint32_t val, int bits);
};
