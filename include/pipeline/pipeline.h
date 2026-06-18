#pragma once
#include "pipeline_regs.h"
#include "hazard_unit.h"
#include "cpu/register_file.h"
#include "cpu/memory.h"
#include "cpu/alu.h"
#include <vector>
#include <memory>

// Интерфейс наблюдателя (паттерн Observer)
class IPipelineObserver {
public:
    virtual ~IPipelineObserver() = default;
    virtual void onTick(const PipelineState& state) = 0;
};

class Pipeline {
public:
    Pipeline(RegisterFile& rf, Memory& mem,
             std::unique_ptr<IHazardStrategy> strategy);

    // Один такт конвейера
    bool step(uint32_t& pc);

    void flush();
    void reset(uint32_t startPC = 0);

    const PipelineState& state() const { return state_; }

    void subscribe  (IPipelineObserver* obs);
    void unsubscribe(IPipelineObserver* obs);

    uint64_t stallCount() const { return stallCount_; }
    uint64_t flushCount() const { return flushCount_; }

private:
    RegisterFile& rf_;
    Memory&       mem_;
    ALU           alu_;
    HazardUnit    hazard_;
    PipelineState state_;

    uint64_t stallCount_ = 0;
    uint64_t flushCount_ = 0;

    std::vector<IPipelineObserver*> observers_;

    // Стадии конвейера
    MEMWBReg stageWB (const MEMWBReg& in);
    MEMWBReg stageMEM(const EXMEMReg& in);
    EXMEMReg stageEX (const IDEXReg&  in,
                      const HazardUnit::ForwardDecision& fwd);
    IDEXReg  stageID (const IFIDReg&  in, bool stall);
    IFIDReg  stageIF (uint32_t& pc,       bool stall);

    void notify();
};
