#pragma once
#include "common.h"
#include <cstdint>

struct ALUFlags {
    bool zero     = false;
    bool negative = false;
};

class ALU {
public:
    int32_t add (int32_t a, int32_t b);
    int32_t sub (int32_t a, int32_t b);
    int32_t mul (int32_t a, int32_t b);
    int32_t div (int32_t a, int32_t b); // бросает исключение при b==0

    int32_t and_(int32_t a, int32_t b);
    int32_t or_ (int32_t a, int32_t b);
    int32_t xor_(int32_t a, int32_t b);

    int32_t sll (int32_t a, int32_t shamt); // сдвиг влево
    int32_t srl (int32_t a, int32_t shamt); // логический сдвиг вправо
    int32_t sra (int32_t a, int32_t shamt); // арифметический сдвиг вправо

    int32_t slt (int32_t a, int32_t b);     // 1 если a < b (знаковое)
    int32_t sltu(int32_t a, int32_t b);     // 1 если a < b (беззнаковое)

    int32_t execute(Opcode op, int32_t a, int32_t b);

    const ALUFlags& flags() const { return flags_; }

private:
    ALUFlags flags_{};
    void updateFlags(int32_t result);
};
