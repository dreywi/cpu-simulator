#include "config.h"

Config Config::defaults() {
    return {};
}

Config Config::fromFile(const std::string& path) {
    Config cfg;
    // упрощённый парсер key: value
    FILE* f = fopen(path.c_str(), "r");
    if (!f) return cfg;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        std::string s(line);
        if (s.empty() || s[0] == '#') continue;
        auto pos = s.find(':');
        if (pos == std::string::npos) continue;
        std::string key = s.substr(0, pos);
        std::string val = s.substr(pos + 1);
        // убрать пробелы
        while (!key.empty() && key[0] == ' ') key.erase(0,1);
        while (!val.empty() && (val[0]==' '||val[0]=='\n'||val[0]=='\r'))
            val.erase(0,1);
        while (!val.empty() && (val.back()=='\n'||val.back()=='\r'||val.back()==' '))
            val.pop_back();
        if (key == "memory_size")     cfg.memorySize     = std::stoul(val);
        if (key == "hazard_strategy") cfg.hazardStrategy = val;
        if (key == "verbose")         cfg.verbose        = (val == "true");
        if (key == "max_cycles")      cfg.maxCycles      = std::stoul(val);
    }
    fclose(f);
    return cfg;
}
