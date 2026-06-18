#include "pipeline/hazard_unit.h"

HazardAction ForwardingStrategy::resolveDataHazard(
    uint8_t srcRd, uint8_t consRs, bool producerIsLoad)
{
    if (srcRd == 0 || consRs == 0 || srcRd != consRs)
        return HazardAction::NONE;
    return producerIsLoad ? HazardAction::STALL : HazardAction::FORWARD_EX;
}

HazardAction StallOnlyStrategy::resolveDataHazard(
    uint8_t srcRd, uint8_t consRs, bool)
{
    if (srcRd == 0 || consRs == 0 || srcRd != consRs)
        return HazardAction::NONE;
    return HazardAction::STALL;
}

HazardUnit::HazardUnit(std::unique_ptr<IHazardStrategy> s)
    : strategy_(std::move(s)) {}

HazardUnit::ForwardDecision HazardUnit::analyse(PipelineState& st) {
    ForwardDecision fwd;
    st.stallIF = st.stallID = st.flushIF = st.flushID = false;
    st.dataHazardOccurred = st.controlHazardOccurred = false;

    // Control hazard: ветвление
    if (st.exmem.valid && st.exmem.branchTaken) {
        st.flushIF = st.flushID = true;
        st.controlHazardOccurred = true;
        return fwd;
    }

    // Load-use hazard: LW в EX, следующая инструкция читает тот же регистр
    if (st.idex.valid && st.idex.instr.isLoad()
        && st.idex.instr.rd != 0 && st.ifid.valid)
    {
        try {
            auto ni = DecodedInstr::decode(st.ifid.rawInstr, st.ifid.pc);
            uint8_t lrd = st.idex.instr.rd;
            bool dep =
                strategy_->resolveDataHazard(lrd, ni.rs1, true) == HazardAction::STALL
             || strategy_->resolveDataHazard(lrd, ni.rs2, true) == HazardAction::STALL;
            if (dep) {
                st.stallIF = st.stallID = true;
                st.dataHazardOccurred = true;
                return fwd;
            }
        } catch (...) {}
    }

    // EX forwarding: exmem -> idex
    if (st.exmem.valid && st.exmem.instr.writesRd() && st.idex.valid) {
        uint8_t p = st.exmem.instr.rd;
        if (strategy_->resolveDataHazard(p, st.idex.instr.rs1, false)
            != HazardAction::NONE) {
            fwd.forwardRs1FromEX = true;
            fwd.exValue = st.exmem.aluResult;
            st.dataHazardOccurred = true;
        }
        if (strategy_->resolveDataHazard(p, st.idex.instr.rs2, false)
            != HazardAction::NONE) {
            fwd.forwardRs2FromEX = true;
            fwd.exValue = st.exmem.aluResult;
            st.dataHazardOccurred = true;
        }
    }

    // MEM forwarding: memwb -> idex
    if (st.memwb.valid && st.memwb.instr.writesRd() && st.idex.valid) {
        uint8_t p = st.memwb.instr.rd;
        if (!fwd.forwardRs1FromEX &&
            strategy_->resolveDataHazard(p, st.idex.instr.rs1, false)
            != HazardAction::NONE) {
            fwd.forwardRs1FromMEM = true;
            fwd.memValue = st.memwb.result;
            st.dataHazardOccurred = true;
        }
        if (!fwd.forwardRs2FromEX &&
            strategy_->resolveDataHazard(p, st.idex.instr.rs2, false)
            != HazardAction::NONE) {
            fwd.forwardRs2FromMEM = true;
            fwd.memValue = st.memwb.result;
            st.dataHazardOccurred = true;
        }
    }

    return fwd;
}
