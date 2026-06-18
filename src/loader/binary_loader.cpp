#include "loader/binary_loader.h"
#include <fstream>
#include <stdexcept>

uint32_t BinaryLoader::loadFlat(const std::string& path,
                                Memory& mem,
                                uint32_t offset)
{
    std::ifstream f(path, std::ios::binary);
    if (!f)
        throw std::runtime_error("Cannot open file: " + path);
    std::vector<uint8_t> buf(
        std::istreambuf_iterator<char>(f), {});
    mem.load(buf, offset);
    return static_cast<uint32_t>(buf.size() / 4);
}

uint32_t BinaryLoader::loadWords(const std::vector<uint32_t>& words,
                                 Memory& mem,
                                 uint32_t offset)
{
    std::vector<uint8_t> buf;
    buf.reserve(words.size() * 4);
    for (uint32_t w : words) {
        buf.push_back( w        & 0xFF);
        buf.push_back((w >>  8) & 0xFF);
        buf.push_back((w >> 16) & 0xFF);
        buf.push_back((w >> 24) & 0xFF);
    }
    mem.load(buf, offset);
    return static_cast<uint32_t>(words.size());
}
