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
    static constexpr std::uint8_t s_writeCommand = 0x38;
    static constexpr std::uint8_t s_readCommand = 0xEB;

    Vtop& m_top;
    unsigned char& m_ssPin;
    bool m_writable;
    std::uint8_t m_command = 0;
    std::uint8_t m_byte = 0;
    std::uint32_t m_address = 0;
    unsigned int m_cycle = 0;
    unsigned char m_lastSck = 0;
    std::vector<std::uint8_t> m_memory;
};

} // namespace imp_verilog_sim
