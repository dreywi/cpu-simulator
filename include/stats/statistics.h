#pragma once
#include "pipeline/pipeline.h"
#include <cstdint>
#include <string>

class Statistics : public IPipelineObserver {
public:
    void onTick(const PipelineState& s) override;
    void reset();

    uint64_t cycleCount()         const { return cycles_; }
    uint64_t instrCount()         const { return instrs_; }
    uint64_t stallCount()         const { return stalls_; }
    uint64_t dataHazardCount()    const { return dataHazards_; }
    uint64_t controlHazardCount() const { return ctrlHazards_; }

    double      cpi()    const;
    std::string report() const;

private:
    uint64_t cycles_      = 0;
    uint64_t instrs_      = 0;
    uint64_t stalls_      = 0;
    uint64_t dataHazards_ = 0;
    uint64_t ctrlHazards_ = 0;
};
