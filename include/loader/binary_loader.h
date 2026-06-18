#pragma once
#include "cpu/memory.h"
#include <string>
#include <vector>

class BinaryLoader {
public:
    // Загрузить файл с диска
    static uint32_t loadFlat(const std::string& path,
                             Memory& mem,
                             uint32_t offset = 0);

    // Загрузить из вектора слов (удобно для тестов)
    static uint32_t loadWords(const std::vector<uint32_t>& words,
                              Memory& mem,
                              uint32_t offset = 0);
};
