#pragma once
#include "config.h"
#include "cpu/register_file.h"
#include "cpu/memory.h"
#include "pipeline/pipeline.h"
#include "stats/statistics.h"
#include <memory>
#include <vector>
#include <string>

class Simulator {
public:
    explicit Simulator(const Config& cfg = Config::defaults());

    // Загрузка программы
    uint32_t loadFile (const std::string& path);
    uint32_t loadWords(const std::vector<uint32_t>& words);

    // Выполнение
    void run();
    bool step();
    void reset();

    // Состояние
    const std::array<int32_t, 32>& registers() const { return rf_.all(); }
    uint32_t                       pc()         const { return pc_; }
    Memory&                        memory()           { return mem_; }
    const Memory&                  memory()     const { return mem_; }
    const Statistics&              stats()      const { return stats_; }
    const PipelineState&           pipelineState() const {
        return pipeline_->state();
    }
    bool done() const { return done_; }

    // Точки останова
    void addBreakpoint   (uint32_t addr);
    void removeBreakpoint(uint32_t addr);
    void clearBreakpoints();
    bool isBreakpoint    (uint32_t addr) const;

private:
    Config       cfg_;
    Memory       mem_;
    RegisterFile rf_;
    Statistics   stats_;
    std::unique_ptr<Pipeline> pipeline_;

    uint32_t pc_         = 0;
    uint64_t cycleCount_ = 0;
    bool     done_       = false;

    std::vector<uint32_t> breakpoints_;
};
