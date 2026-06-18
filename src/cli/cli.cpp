#include "cli/cli.h"
#include <iostream>
#include <sstream>
#include <iomanip>

struct LoadCmd : ICommand {
    Simulator& sim;
    explicit LoadCmd(Simulator& s) : sim(s) {}
    void execute(const std::vector<std::string>& args) override {
        if (args.empty()) {
            std::cout << "Использование: load <файл>\n";
            return;
        }
        uint32_t n = sim.loadFile(args[0]);
        std::cout << "Загружено " << n << " инструкций.\n";
    }
    std::string help() const override {
        return "load <file>  - загрузить бинарный файл";
    }
};

struct RunCmd : ICommand {
    Simulator& sim;
    explicit RunCmd(Simulator& s) : sim(s) {}
    void execute(const std::vector<std::string>&) override {
        sim.run();
        std::cout << "Выполнение завершено.\n";
    }
    std::string help() const override {
        return "run          - выполнить до конца";
    }
};

struct StepCmd : ICommand {
    Simulator& sim;
    explicit StepCmd(Simulator& s) : sim(s) {}
    void execute(const std::vector<std::string>& args) override {
        int n = args.empty() ? 1 : std::stoi(args[0]);
        for (int i = 0; i < n && !sim.done(); ++i)
            sim.step();
        std::cout << "PC = 0x" << std::hex
                  << sim.pc() << std::dec << "\n";
    }
    std::string help() const override {
        return "step [N]     - выполнить N тактов";
    }
};

struct RegCmd : ICommand {
    Simulator& sim;
    explicit RegCmd(Simulator& s) : sim(s) {}
    void execute(const std::vector<std::string>&) override {
        const char* names[32] = {
            "x0/zero","x1/ra","x2/sp","x3/gp","x4/tp",
            "x5/t0","x6/t1","x7/t2","x8/s0","x9/s1",
            "x10/a0","x11/a1","x12/a2","x13/a3",
            "x14/a4","x15/a5","x16/a6","x17/a7",
            "x18/s2","x19/s3","x20/s4","x21/s5",
            "x22/s6","x23/s7","x24/s8","x25/s9",
            "x26/s10","x27/s11","x28/t3","x29/t4",
            "x30/t5","x31/t6"
        };
        const auto& regs = sim.registers();
        for (int i = 0; i < 32; i += 2) {
            for (int j = i; j < i + 2 && j < 32; ++j) {
                std::cout << std::setw(10) << std::left
                          << names[j] << " = "
                          << std::setw(12) << std::right
                          << regs[j] << "  (0x"
                          << std::hex << std::setw(8)
                          << std::setfill('0')
                          << static_cast<uint32_t>(regs[j])
                          << std::dec << std::setfill(' ')
                          << ")  ";
            }
            std::cout << "\n";
        }
        std::cout << "PC = 0x" << std::hex
                  << sim.pc() << std::dec << "\n";
    }
    std::string help() const override {
        return "reg          - показать регистры";
    }
};

struct MemCmd : ICommand {
    Simulator& sim;
    explicit MemCmd(Simulator& s) : sim(s) {}
    void execute(const std::vector<std::string>& args) override {
        uint32_t addr  = args.size() > 0
            ? std::stoul(args[0], nullptr, 0) : 0;
        uint32_t count = args.size() > 1
            ? std::stoul(args[1]) : 8;
        for (uint32_t i = 0; i < count; ++i) {
            if (i % 4 == 0)
                std::cout << "0x" << std::hex
                          << std::setw(8) << std::setfill('0')
                          << (addr + i * 4) << ": "
                          << std::dec << std::setfill(' ');
            try {
                std::cout << "0x" << std::hex
                          << std::setw(8) << std::setfill('0')
                          << sim.memory().readWord(addr + i * 4)
                          << std::dec << std::setfill(' ')
                          << "  ";
            } catch (...) {
                std::cout << "??????????  ";
            }
            if ((i + 1) % 4 == 0) std::cout << "\n";
        }
        std::cout << "\n";
    }
    std::string help() const override {
        return "mem <addr> [n] - дамп памяти";
    }
};

struct PipeCmd : ICommand {
    Simulator& sim;
    explicit PipeCmd(Simulator& s) : sim(s) {}
    void execute(const std::vector<std::string>&) override {
        const auto& st = sim.pipelineState();
        auto stg = [](bool valid,
                      const std::string& mn,
                      uint32_t pc) -> std::string {
            if (!valid) return "[bubble]";
            std::ostringstream o;
            o << mn << " @ 0x" << std::hex << pc;
            return o.str();
        };
        std::ostringstream ifpc;
        ifpc << std::hex << st.ifid.pc;
        std::cout << "Takt " << st.cycle << ":\n"
            << "  IF : "
            << (st.ifid.valid ? "0x" + ifpc.str() : "[bubble]")
            << "\n"
            << "  ID : "
            << stg(st.idex.valid,
                   st.idex.instr.mnemonic(),
                   st.idex.instr.pc) << "\n"
            << "  EX : "
            << stg(st.exmem.valid,
                   st.exmem.instr.mnemonic(),
                   st.exmem.instr.pc) << "\n"
            << "  MEM: "
            << stg(st.memwb.valid,
                   st.memwb.instr.mnemonic(),
                   st.memwb.instr.pc) << "\n"
            << "  WB : [last]\n";
    }
    std::string help() const override {
        return "pipe         - состояние конвейера";
    }
};

struct StatsCmd : ICommand {
    Simulator& sim;
    explicit StatsCmd(Simulator& s) : sim(s) {}
    void execute(const std::vector<std::string>&) override {
        std::cout << "=== Statistika ===\n"
                  << sim.stats().report();
    }
    std::string help() const override {
        return "stats        - статистика выполнения";
    }
};

struct BpCmd : ICommand {
    Simulator& sim;
    explicit BpCmd(Simulator& s) : sim(s) {}
    void execute(const std::vector<std::string>& args) override {
        if (args.empty()) {
            std::cout << "Использование: bp <адрес>\n";
            return;
        }
        uint32_t addr = std::stoul(args[0], nullptr, 0);
        sim.addBreakpoint(addr);
        std::cout << "Breakpoint: 0x"
                  << std::hex << addr << std::dec << "\n";
    }
    std::string help() const override {
        return "bp <addr>    - добавить точку останова";
    }
};

struct ResetCmd : ICommand {
    Simulator& sim;
    explicit ResetCmd(Simulator& s) : sim(s) {}
    void execute(const std::vector<std::string>&) override {
        sim.reset();
        std::cout << "Simulator sbrosen.\n";
    }
    std::string help() const override {
        return "reset        - сбросить симулятор";
    }
};

CLI::CLI(Simulator& sim) : sim_(sim) { registerAll(); }

void CLI::registerAll() {
    commands_["load"]  = std::make_unique<LoadCmd> (sim_);
    commands_["run"]   = std::make_unique<RunCmd>  (sim_);
    commands_["step"]  = std::make_unique<StepCmd> (sim_);
    commands_["s"]     = std::make_unique<StepCmd> (sim_);
    commands_["reg"]   = std::make_unique<RegCmd>  (sim_);
    commands_["r"]     = std::make_unique<RegCmd>  (sim_);
    commands_["mem"]   = std::make_unique<MemCmd>  (sim_);
    commands_["pipe"]  = std::make_unique<PipeCmd> (sim_);
    commands_["stats"] = std::make_unique<StatsCmd>(sim_);
    commands_["bp"]    = std::make_unique<BpCmd>   (sim_);
    commands_["reset"] = std::make_unique<ResetCmd>(sim_);
}

void CLI::printHelp() const {
    std::cout << "Dostupnye komandy:\n";
    for (const auto& [name, cmd] : commands_)
        std::cout << "  " << cmd->help() << "\n";
    std::cout << "  help         - spravka\n"
              << "  quit/exit    - vyhod\n";
}

std::string CLI::readLine(const std::string& prompt) const {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s)) return "quit";
    return s;
}

void CLI::dispatch(const std::string& line) {
    std::istringstream iss(line);
    std::string cmd;
    if (!(iss >> cmd) || cmd.empty()) return;
    if (cmd == "help" || cmd == "?") {
        printHelp(); return;
    }
    std::vector<std::string> args;
    std::string tok;
    while (iss >> tok) args.push_back(tok);
    auto it = commands_.find(cmd);
    if (it == commands_.end()) {
        std::cout << "Neizvestnaya komanda: \""
                  << cmd << "\". Vvedite help.\n";
        return;
    }
    try { it->second->execute(args); }
    catch (const std::exception& e) {
        std::cout << "Oshibka: " << e.what() << "\n";
    }
}

void CLI::run() {
    std::cout << "=== CPU Simulator ===\n"
              << "Vvedite help dlya spiska komand.\n\n";
    while (true) {
        std::string line = readLine("(cpu_sim) ");
        if (line == "quit" || line == "exit") break;
        dispatch(line);
    }
}
