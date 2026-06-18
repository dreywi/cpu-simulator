#pragma once
#include <cstdint>
#include <string>

struct Config {
    uint32_t    memorySize     = 64 * 1024;    // размер памяти: 64 КиБ
    std::string hazardStrategy = "forwarding"; // "forwarding" или "stall"
    bool        verbose        = false;
    uint32_t    maxCycles      = 1000000;      // защита от бесконечного цикла

    static Config defaults();
    static Config fromFile(const std::string& path);
};
