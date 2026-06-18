#include "simulator.h"
#include "config.h"
#include "cli/cli.h"
#include <iostream>

int main(int argc, char* argv[]) {
    Config cfg = Config::defaults();
    std::string binaryPath;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--config" && i + 1 < argc)
            cfg = Config::fromFile(argv[++i]);
        else if (arg == "--stall")
            cfg.hazardStrategy = "stall";
        else if (arg == "--verbose")
            cfg.verbose = true;
        else if (arg[0] != '-')
            binaryPath = arg;
    }

    Simulator sim(cfg);

    if (!binaryPath.empty()) {
        try {
            uint32_t n = sim.loadFile(binaryPath);
            std::cout << "Загружено " << n
                      << " инструкций.\n";
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
            return 1;
        }
    }

    CLI cli(sim);
    cli.run();
    return 0;
}
