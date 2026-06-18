#include "cpu/instruction.h"

int32_t DecodedInstr::signExtend(uint32_t val, int bits) {
    if (bits <= 0 || bits >= 32) return static_cast<int32_t>(val);
    uint32_t mask = 1u << (bits - 1);
    return static_cast<int32_t>((val ^ mask) - mask);
}

DecodedInstr DecodedInstr::nop(uint32_t pc) {
    DecodedInstr d;
    d.type = InstrType::NOP; d.opcode = Opcode::NOP;
    d.pc = pc; d.valid = true;
    return d;
}

DecodedInstr DecodedInstr::decode(uint32_t raw, uint32_t pc) {
    uint8_t opcode = raw & 0x7F;
    switch (opcode) {
        case 0x33: return decodeR(raw, pc);
        case 0x13: return decodeI(raw, pc);
        case 0x03: return decodeI(raw, pc);
        case 0x67: return decodeI(raw, pc);
        case 0x23: return decodeS(raw, pc);
        case 0x63: return decodeB(raw, pc);
        case 0x37: return decodeU(raw, pc);
        case 0x17: return decodeU(raw, pc);
        case 0x6F: return decodeJ(raw, pc);
        default:   throw UnknownOpcodeError(opcode);
    }
}

DecodedInstr DecodedInstr::decodeR(uint32_t raw, uint32_t pc) {
    DecodedInstr d;
    d.type  = InstrType::R;
    d.rd    = (raw >>  7) & 0x1F;
    d.rs1   = (raw >> 15) & 0x1F;
    d.rs2   = (raw >> 20) & 0x1F;
    uint8_t f3 = (raw >> 12) & 0x7;
    uint8_t f7 = (raw >> 25) & 0x7F;
    d.pc = pc; d.valid = true;
    switch (f3) {
        case 0x0: d.opcode = (f7==0x20) ? Opcode::SUB : Opcode::ADD; break;
        case 0x1: d.opcode = Opcode::SLL; break;
        case 0x2: d.opcode = Opcode::SLT; break;
        case 0x4: d.opcode = Opcode::XOR; break;
        case 0x5: d.opcode = (f7==0x20) ? Opcode::SRA : Opcode::SRL; break;
        case 0x6: d.opcode = Opcode::OR;  break;
        case 0x7: d.opcode = Opcode::AND; break;
        default:  throw UnknownOpcodeError(raw & 0x7F);
    }
    return d;
}

DecodedInstr DecodedInstr::decodeI(uint32_t raw, uint32_t pc) {
    DecodedInstr d;
    d.type = InstrType::I;
    d.rd   = (raw >>  7) & 0x1F;
    d.rs1  = (raw >> 15) & 0x1F;
    d.imm  = signExtend(raw >> 20, 12);
    d.pc   = pc; d.valid = true;
    uint8_t op = raw & 0x7F;
    uint8_t f3 = (raw >> 12) & 0x7;
    if (op == 0x03) {
        switch (f3) {
            case 0x0: d.opcode = Opcode::LB;  break;
            case 0x2: d.opcode = Opcode::LW;  break;
            case 0x4: d.opcode = Opcode::LBU; break;
            default:  d.opcode = Opcode::LW;  break;
        }
    } else if (op == 0x67) {
        d.opcode = Opcode::JALR;
    } else {
        switch (f3) {
            case 0x0: d.opcode = Opcode::ADDI; break;
            case 0x2: d.opcode = Opcode::SLTI; break;
            case 0x4: d.opcode = Opcode::XORI; break;
            case 0x6: d.opcode = Opcode::ORI;  break;
            case 0x7: d.opcode = Opcode::ANDI; break;
            case 0x1: d.opcode = Opcode::SLLI; d.imm=(raw>>20)&0x1F; break;
            case 0x5: d.opcode = Opcode::SRLI; d.imm=(raw>>20)&0x1F; break;
            default:  d.opcode = Opcode::ADDI; break;
        }
    }
    return d;
}

DecodedInstr DecodedInstr::decodeS(uint32_t raw, uint32_t pc) {
    DecodedInstr d;
    d.type = InstrType::S;
    d.rs1  = (raw >> 15) & 0x1F;
    d.rs2  = (raw >> 20) & 0x1F;
    uint32_t hi = (raw >> 25) & 0x7F;
    uint32_t lo = (raw >>  7) & 0x1F;
    d.imm  = signExtend((hi << 5) | lo, 12);
    d.pc   = pc; d.valid = true;
    d.opcode = ((raw >> 12) & 0x7) == 0x0 ? Opcode::SB : Opcode::SW;
    return d;
}

DecodedInstr DecodedInstr::decodeB(uint32_t raw, uint32_t pc) {
    DecodedInstr d;
    d.type = InstrType::B;
    d.rs1  = (raw >> 15) & 0x1F;
    d.rs2  = (raw >> 20) & 0x1F;
    uint32_t i12   = (raw >> 31) & 0x1;
    uint32_t i10_5 = (raw >> 25) & 0x3F;
    uint32_t i4_1  = (raw >>  8) & 0xF;
    uint32_t i11   = (raw >>  7) & 0x1;
    d.imm  = signExtend((i12<<12)|(i11<<11)|(i10_5<<5)|(i4_1<<1), 13);
    d.pc   = pc; d.valid = true;
    switch ((raw >> 12) & 0x7) {
        case 0x0: d.opcode = Opcode::BEQ;  break;
        case 0x1: d.opcode = Opcode::BNE;  break;
        case 0x4: d.opcode = Opcode::BLT;  break;
        case 0x5: d.opcode = Opcode::BGE;  break;
        case 0x6: d.opcode = Opcode::BLTU; break;
        case 0x7: d.opcode = Opcode::BGEU; break;
        default:  d.opcode = Opcode::BEQ;  break;
    }
    return d;
}

DecodedInstr DecodedInstr::decodeU(uint32_t raw, uint32_t pc) {
    DecodedInstr d;
    d.type   = InstrType::U;
    d.rd     = (raw >> 7) & 0x1F;
    d.imm    = static_cast<int32_t>(raw & 0xFFFFF000);
    d.pc     = pc; d.valid = true;
    d.opcode = ((raw & 0x7F) == 0x37) ? Opcode::LUI : Opcode::AUIPC;
    return d;
}

DecodedInstr DecodedInstr::decodeJ(uint32_t raw, uint32_t pc) {
    DecodedInstr d;
    d.type  = InstrType::J;
    d.rd    = (raw >> 7) & 0x1F;
    uint32_t i20    = (raw >> 31) & 0x1;
    uint32_t i10_1  = (raw >> 21) & 0x3FF;
    uint32_t i11    = (raw >> 20) & 0x1;
    uint32_t i19_12 = (raw >> 12) & 0xFF;
    d.imm   = signExtend((i20<<20)|(i19_12<<12)|(i11<<11)|(i10_1<<1), 21);
    d.pc    = pc; d.valid = true; d.opcode = Opcode::JAL;
    return d;
}

bool DecodedInstr::isLoad()   const {
    return opcode==Opcode::LW || opcode==Opcode::LB || opcode==Opcode::LBU;
}
bool DecodedInstr::isStore()  const {
    return opcode==Opcode::SW || opcode==Opcode::SB;
}
bool DecodedInstr::isBranch() const { return type==InstrType::B; }
bool DecodedInstr::isJump()   const {
    return opcode==Opcode::JAL || opcode==Opcode::JALR;
}
bool DecodedInstr::writesRd() const {
    return valid && type!=InstrType::NOP
        && !isStore() && !isBranch() && rd!=0;
}

std::string DecodedInstr::mnemonic() const {
    switch(opcode) {
        case Opcode::ADD:  return "ADD";
        case Opcode::SUB:  return "SUB";
        case Opcode::AND:  return "AND";
        case Opcode::OR:   return "OR";
        case Opcode::XOR:  return "XOR";
        case Opcode::SLL:  return "SLL";
        case Opcode::SRL:  return "SRL";
        case Opcode::SRA:  return "SRA";
        case Opcode::SLT:  return "SLT";
        case Opcode::ADDI: return "ADDI";
        case Opcode::ANDI: return "ANDI";
        case Opcode::ORI:  return "ORI";
        case Opcode::XORI: return "XORI";
        case Opcode::SLTI: return "SLTI";
        case Opcode::SLLI: return "SLLI";
        case Opcode::SRLI: return "SRLI";
        case Opcode::LW:   return "LW";
        case Opcode::LB:   return "LB";
        case Opcode::LBU:  return "LBU";
        case Opcode::JALR: return "JALR";
        case Opcode::SW:   return "SW";
        case Opcode::SB:   return "SB";
        case Opcode::BEQ:  return "BEQ";
        case Opcode::BNE:  return "BNE";
        case Opcode::BLT:  return "BLT";
        case Opcode::BGE:  return "BGE";
        case Opcode::BLTU: return "BLTU";
        case Opcode::BGEU: return "BGEU";
        case Opcode::LUI:  return "LUI";
        case Opcode::AUIPC:return "AUIPC";
        case Opcode::JAL:  return "JAL";
        default:           return "NOP";
    }
}
