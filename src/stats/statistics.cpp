#include "stats/statistics.h"
#include <sstream>
#include <iomanip>

void Statistics::onTick(const PipelineState& s) {
    ++cycles_;
    if (s.completedInstr)        ++instrs_;
    if (s.stallIF)               ++stalls_;
    if (s.dataHazardOccurred)    ++dataHazards_;
    if (s.controlHazardOccurred) ++ctrlHazards_;
}

void Statistics::reset() {
    cycles_ = instrs_ = stalls_ = dataHazards_ = ctrlHazards_ = 0;
}

double Statistics::cpi() const {
    return instrs_ == 0 ? 0.0
        : static_cast<double>(cycles_) / instrs_;
}

std::string Statistics::report() const {
    std::ostringstream oss;
    oss << "  Инструкций выполнено : " << instrs_      << "\n"
        << "  Тактов               : " << cycles_      << "\n"
        << std::fixed << std::setprecision(2)
        << "  CPI                  : " << cpi()        << "\n"
        << "  Задержек (stall)     : " << stalls_      << "\n"
        << "  Data hazard          : " << dataHazards_ << "\n"
        << "  Control hazard       : " << ctrlHazards_ << "\n";
    return oss.str();
}
