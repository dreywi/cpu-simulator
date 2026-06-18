#pragma once
#include "cpu/instruction.h"
#include <cstdint>

// Между стадиями IF и ID
struct IFIDReg {
    uint32_t pc       = 0;
    uint32_t rawInstr = 0;
    bool     valid    = false;
};

// Между стадиями ID и EX
struct IDEXReg {
    DecodedInstr instr;
    int32_t      rs1Val = 0;
    int32_t      rs2Val = 0;
    bool         valid  = false;
};

// Между стадиями EX и MEM
struct EXMEMReg {
    DecodedInstr instr;
    int32_t      aluResult   = 0;
    int32_t      rs2Val      = 0;
    bool         branchTaken  = false;
    uint32_t     branchTarget = 0;
    bool         valid        = false;
};

// Между стадиями MEM и WB
struct MEMWBReg {
    DecodedInstr instr;
    int32_t      result = 0;
    bool         valid  = false;
};

// Полное состояние конвейера (для статистики и отладки)
struct PipelineState {
    IFIDReg  ifid;
    IDEXReg  idex;
    EXMEMReg exmem;
    MEMWBReg memwb;

    uint64_t cycle  = 0;
    bool stallIF    = false;
    bool stallID    = false;
    bool flushIF    = false;
    bool flushID    = false;

    bool dataHazardOccurred    = false;
    bool controlHazardOccurred = false;
    bool completedInstr        = false;
};
