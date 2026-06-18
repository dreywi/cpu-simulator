#include "pipeline/pipeline.h"
#include <algorithm>

Pipeline::Pipeline(RegisterFile& rf, Memory& mem,
                   std::unique_ptr<IHazardStrategy> strat)
    : rf_(rf), mem_(mem), hazard_(std::move(strat)) {}

void Pipeline::subscribe(IPipelineObserver* obs) {
    observers_.push_back(obs);
}

void Pipeline::unsubscribe(IPipelineObserver* obs) {
    observers_.erase(
        std::remove(observers_.begin(), observers_.end(), obs),
        observers_.end());
}

void Pipeline::reset(uint32_t) {
    state_      = PipelineState{};
    stallCount_ = flushCount_ = 0;
}

void Pipeline::flush() {
    state_.ifid = IFIDReg{};
    state_.idex = IDEXReg{};
    ++flushCount_;
}

void Pipeline::notify() {
    for (auto* obs : observers_) obs->onTick(state_);
}

// ── Стадия WB: записываем результат в регистровый файл ───────────────────────
MEMWBReg Pipeline::stageWB(const MEMWBReg& in) {
    if (in.valid && in.instr.writesRd())
        rf_.write(in.instr.rd, in.result);
    state_.completedInstr =
        in.valid && in.instr.type != InstrType::NOP;
    return {};
}

// ── Стадия MEM: читаем или пишем в память ────────────────────────────────────
MEMWBReg Pipeline::stageMEM(const EXMEMReg& in) {
    MEMWBReg out;
    if (!in.valid) return out;
    out.instr = in.instr;
    out.valid = true;
    try {
        if (in.instr.isLoad()) {
            if (in.instr.opcode == Opcode::LW)
                out.result = static_cast<int32_t>(
                    mem_.readWord(in.aluResult));
            else if (in.instr.opcode == Opcode::LB)
                out.result = mem_.readByteS(in.aluResult);
            else
                out.result = mem_.readByte(in.aluResult);
        } else if (in.instr.isStore()) {
            if (in.instr.opcode == Opcode::SW)
                mem_.writeWord(in.aluResult,
                    static_cast<uint32_t>(in.rs2Val));
            else
                mem_.writeByte(in.aluResult,
                    static_cast<uint8_t>(in.rs2Val));
            out.result = 0;
        } else {
            out.result = in.aluResult;
        }
    } catch (const MemoryAccessError&) {
        out.result = 0;
    }
    return out;
}

// ── Стадия EX: выполняем операцию в АЛУ ──────────────────────────────────────
EXMEMReg Pipeline::stageEX(const IDEXReg& in,
                             const HazardUnit::ForwardDecision& fwd) {
    EXMEMReg out;
    if (!in.valid) return out;
    out.instr = in.instr;
    out.valid = true;

    int32_t a = in.rs1Val;
    int32_t b = in.rs2Val;
    if (fwd.forwardRs1FromEX)  a = fwd.exValue;
    if (fwd.forwardRs1FromMEM) a = fwd.memValue;
    if (fwd.forwardRs2FromEX)  b = fwd.exValue;
    if (fwd.forwardRs2FromMEM) b = fwd.memValue;

    int32_t aluB = b;
    const auto& inst = in.instr;
    if (inst.type == InstrType::I || inst.type == InstrType::S ||
        inst.type == InstrType::U || inst.type == InstrType::J)
        aluB = inst.imm;

    int32_t aluA = a;
    if (inst.opcode == Opcode::LUI)   aluA = 0;
    if (inst.opcode == Opcode::AUIPC ||
        inst.opcode == Opcode::JAL)
        aluA = static_cast<int32_t>(inst.pc);

    out.aluResult = alu_.execute(inst.opcode, aluA, aluB);
    out.rs2Val    = b;

    if (inst.isBranch()) {
        out.branchTaken  = (out.aluResult != 0);
        out.branchTarget = static_cast<uint32_t>(
            static_cast<int32_t>(inst.pc) + inst.imm);
    } else if (inst.opcode == Opcode::JAL) {
        out.branchTaken  = true;
        out.branchTarget = static_cast<uint32_t>(
            static_cast<int32_t>(inst.pc) + inst.imm);
        out.aluResult    = static_cast<int32_t>(inst.pc + 4);
    } else if (inst.opcode == Opcode::JALR) {
        out.branchTaken  = true;
        out.branchTarget = static_cast<uint32_t>(a + inst.imm) & ~1u;
        out.aluResult    = static_cast<int32_t>(inst.pc + 4);
    }
    return out;
}

// ── Стадия ID: декодируем инструкцию и читаем регистры ───────────────────────
IDEXReg Pipeline::stageID(const IFIDReg& in, bool stall) {
    IDEXReg out;
    if (!in.valid || stall) return out;
    try {
        out.instr  = DecodedInstr::decode(in.rawInstr, in.pc);
        out.rs1Val = rf_.read(out.instr.rs1);
        out.rs2Val = rf_.read(out.instr.rs2);
        out.valid  = true;
    } catch (const UnknownOpcodeError&) {
        out.instr = DecodedInstr::nop(in.pc);
        out.valid = true;
    }
    return out;
}

// ── Стадия IF: читаем инструкцию из памяти ───────────────────────────────────
IFIDReg Pipeline::stageIF(uint32_t& pc, bool stall) {
    IFIDReg out;
    if (stall) { out = state_.ifid; return out; }
    try {
        out.rawInstr = mem_.readWord(pc);
        out.pc       = pc;
        out.valid    = true;
        pc += 4;
    } catch (const MemoryAccessError&) {}
    return out;
}

// ── Главный метод: один такт ──────────────────────────────────────────────────
bool Pipeline::step(uint32_t& pc) {
    ++state_.cycle;

    auto fwd = hazard_.analyse(state_);

    if (state_.flushIF) {
        pc = state_.exmem.branchTarget;
        ++flushCount_;
    }
    if (state_.stallIF) ++stallCount_;

    stageWB(state_.memwb);
    auto newMemwb = stageMEM(state_.exmem);
    auto newExmem = state_.flushID
                  ? EXMEMReg{}
                  : stageEX(state_.idex, fwd);
    auto newIdex  = (state_.flushID || state_.flushIF)
                  ? IDEXReg{}
                  : (state_.stallID
                     ? IDEXReg{}
                     : stageID(state_.ifid, false));
    auto newIfid  = state_.flushIF
                  ? IFIDReg{}
                  : stageIF(pc, state_.stallIF);

    state_.memwb = newMemwb;
    state_.exmem = newExmem;
    state_.idex  = newIdex;
    state_.ifid  = newIfid;

    notify();

    return state_.ifid.valid  || state_.idex.valid  ||
           state_.exmem.valid || state_.memwb.valid;
}
