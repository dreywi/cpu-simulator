#pragma once
#include "common.h"
#include "pipeline_regs.h"
#include <memory>

// Интерфейс стратегии (паттерн Strategy)
class IHazardStrategy {
public:
    virtual ~IHazardStrategy() = default;
    virtual HazardAction resolveDataHazard(
        uint8_t srcRd,
        uint8_t consRs,
        bool    producerIsLoad) = 0;
};

// Стратегия 1: пересылка результата напрямую между стадиями
class ForwardingStrategy : public IHazardStrategy {
public:
    HazardAction resolveDataHazard(
        uint8_t srcRd, uint8_t consRs,
        bool producerIsLoad) override;
};

// Стратегия 2: просто ждать (stall)
class StallOnlyStrategy : public IHazardStrategy {
public:
    HazardAction resolveDataHazard(
        uint8_t srcRd, uint8_t consRs,
        bool producerIsLoad) override;
};

// Блок обнаружения конфликтов
class HazardUnit {
public:
    explicit HazardUnit(std::unique_ptr<IHazardStrategy> strategy);

    struct ForwardDecision {
        bool    forwardRs1FromEX  = false;
        bool    forwardRs1FromMEM = false;
        bool    forwardRs2FromEX  = false;
        bool    forwardRs2FromMEM = false;
        int32_t exValue           = 0;
        int32_t memValue          = 0;
    };

    ForwardDecision analyse(PipelineState& state);

    void setStrategy(std::unique_ptr<IHazardStrategy> s) {
        strategy_ = std::move(s);
    }

private:
    std::unique_ptr<IHazardStrategy> strategy_;
};
