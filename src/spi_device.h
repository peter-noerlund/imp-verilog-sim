#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <vector>

struct Vtop;

namespace imp_verilog_sim
{

class SpiDevice
{
public:
    SpiDevice(Vtop& top, unsigned char& ssPin, std::size_t size, bool writable);

    void load(const std::filesystem::path& filename);
    void eval();

private:
    Vtop& m_top;
    unsigned char& m_ssPin;
    bool m_writable;
    std::vector<std::uint8_t> m_memory;
};

} // namespace imp_verilog_sim
