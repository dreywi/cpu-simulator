#include "simulator.h"
#include "loader/binary_loader.h"
#include <algorithm>

static std::unique_ptr<IHazardStrategy>
makeStrategy(const std::string& name) {
    if (name == "stall")
        return std::make_unique<StallOnlyStrategy>();
    return std::make_unique<ForwardingStrategy>();
}

Simulator::Simulator(const Config& cfg)
    : cfg_(cfg), mem_(cfg.memorySize), rf_()
{
    pipeline_ = std::make_unique<Pipeline>(
        rf_, mem_, makeStrategy(cfg.hazardStrategy));
    pipeline_->subscribe(&stats_);
}

uint32_t Simulator::loadFile(const std::string& path) {
    mem_.reset(); rf_.reset(); stats_.reset();
    pc_ = 0; done_ = false; cycleCount_ = 0;
    pipeline_->reset();
    return BinaryLoader::loadFlat(path, mem_);
}

uint32_t Simulator::loadWords(const std::vector<uint32_t>& words) {
    mem_.reset(); rf_.reset(); stats_.reset();
    pc_ = 0; done_ = false; cycleCount_ = 0;
    pipeline_->reset();
    return BinaryLoader::loadWords(words, mem_);
}

bool Simulator::step() {
    if (done_) return false;
    if (isBreakpoint(pc_)) return false;
    bool active = pipeline_->step(pc_);
    ++cycleCount_;
    if (!active || cycleCount_ >= cfg_.maxCycles)
        done_ = true;
    return !done_;
}

void Simulator::run() {
    while (!done_) {
        if (isBreakpoint(pc_)) break;
        bool active = pipeline_->step(pc_);
        ++cycleCount_;
        if (!active || cycleCount_ >= cfg_.maxCycles) {
            done_ = true;
            break;
        }
    }
}

void Simulator::reset() {
    mem_.reset(); rf_.reset(); stats_.reset();
    pc_ = 0; done_ = false; cycleCount_ = 0;
    pipeline_->reset();
}

void Simulator::addBreakpoint(uint32_t a) {
    breakpoints_.push_back(a);
}

void Simulator::removeBreakpoint(uint32_t a) {
    breakpoints_.erase(
        std::remove(breakpoints_.begin(), breakpoints_.end(), a),
        breakpoints_.end());
}

void Simulator::clearBreakpoints() {
    breakpoints_.clear();
}

bool Simulator::isBreakpoint(uint32_t a) const {
    return std::find(
        breakpoints_.begin(), breakpoints_.end(), a)
        != breakpoints_.end();
}
