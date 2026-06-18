#include "cpu/alu.h"
#include <stdexcept>

void ALU::updateFlags(int32_t result) {
    flags_.zero     = (result == 0);
    flags_.negative = (result < 0);
}

int32_t ALU::add(int32_t a, int32_t b) {
    int32_t r = static_cast<int32_t>(static_cast<uint32_t>(a) + static_cast<uint32_t>(b));
    updateFlags(r); return r;
}

int32_t ALU::sub(int32_t a, int32_t b) {
    int32_t r = static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b));
    updateFlags(r); return r;
}

int32_t ALU::mul(int32_t a, int32_t b) {
    int32_t r = static_cast<int32_t>(static_cast<uint32_t>(a) * static_cast<uint32_t>(b));
    updateFlags(r); return r;
}

int32_t ALU::div(int32_t a, int32_t b) {
    if (b == 0) throw std::domain_error("Division by zero");
    int32_t r = a / b;
    updateFlags(r); return r;
}

int32_t ALU::and_(int32_t a, int32_t b) { int32_t r = a & b; updateFlags(r); return r; }
int32_t ALU::or_ (int32_t a, int32_t b) { int32_t r = a | b; updateFlags(r); return r; }
int32_t ALU::xor_(int32_t a, int32_t b) { int32_t r = a ^ b; updateFlags(r); return r; }

int32_t ALU::sll(int32_t a, int32_t s) {
    int32_t r = static_cast<int32_t>(static_cast<uint32_t>(a) << (s & 0x1F));
    updateFlags(r); return r;
}

int32_t ALU::srl(int32_t a, int32_t s) {
    int32_t r = static_cast<int32_t>(static_cast<uint32_t>(a) >> (s & 0x1F));
    updateFlags(r); return r;
}

int32_t ALU::sra(int32_t a, int32_t s) {
    int32_t r = a >> (s & 0x1F);
    updateFlags(r); return r;
}

int32_t ALU::slt(int32_t a, int32_t b) {
    int32_t r = a < b ? 1 : 0;
    updateFlags(r); return r;
}

int32_t ALU::sltu(int32_t a, int32_t b) {
    int32_t r = (static_cast<uint32_t>(a) < static_cast<uint32_t>(b)) ? 1 : 0;
    updateFlags(r); return r;
}

int32_t ALU::execute(Opcode op, int32_t a, int32_t b) {
    switch (op) {
        case Opcode::ADD:
        case Opcode::ADDI:
        case Opcode::LW:
        case Opcode::LB:
        case Opcode::LBU:
        case Opcode::SW:
        case Opcode::SB:
        case Opcode::LUI:
        case Opcode::AUIPC:
        case Opcode::JAL:
        case Opcode::JALR:  return add(a, b);
        case Opcode::SUB:   return sub(a, b);
        case Opcode::AND:
        case Opcode::ANDI:  return and_(a, b);
        case Opcode::OR:
        case Opcode::ORI:   return or_(a, b);
        case Opcode::XOR:
        case Opcode::XORI:  return xor_(a, b);
        case Opcode::SLL:
        case Opcode::SLLI:  return sll(a, b);
        case Opcode::SRL:
        case Opcode::SRLI:  return srl(a, b);
        case Opcode::SRA:   return sra(a, b);
        case Opcode::SLT:
        case Opcode::SLTI:  return slt(a, b);
        case Opcode::BEQ:   return (a == b) ? 1 : 0;
        case Opcode::BNE:   return (a != b) ? 1 : 0;
        case Opcode::BLT:   return (a <  b) ? 1 : 0;
        case Opcode::BGE:   return (a >= b) ? 1 : 0;
        case Opcode::BLTU:  return (static_cast<uint32_t>(a) < static_cast<uint32_t>(b)) ? 1 : 0;
        case Opcode::BGEU:  return (static_cast<uint32_t>(a) >= static_cast<uint32_t>(b)) ? 1 : 0;
        default: updateFlags(0); return 0;
    }
}
