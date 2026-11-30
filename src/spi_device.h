#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

struct Vtop;

namespace imp_verilog_sim
{

class SpiDevice
{
public:
    enum class Type
    {
        Flash,
        PSRAM
    };

    SpiDevice(std::string_view name, Vtop& top, unsigned char& ssPin, std::size_t size, Type type, bool verbose = false);

    void load(const std::filesystem::path& filename);
    void eval();

private:
    enum class State
    {
        Init,
        Command1,
        Address0,
        Address1,
        Address2,
        Address3,
        Address4,
        Address5,
        Mode0,
        Mode1,
        Wait0,
        Wait1,
        Wait2,
        Wait3,
        Read0,
        Read1,
        Write0,
        Write1,
        Fail
    };

    static constexpr std::uint8_t s_writeCommand = 0x02;
    static constexpr std::uint8_t s_readCommand = 0x0B;

    Vtop& m_top;
    unsigned char& m_ssPin;
    Type m_type;
    State m_state = State::Init;
    bool m_verbose;
    bool m_printing = false;
    std::uint8_t m_command = 0;
    std::uint8_t m_byte = 0;
    std::uint32_t m_address = 0;
    unsigned int m_cycle = 0;
    unsigned char m_lastSck = 0;
    std::vector<std::uint8_t> m_memory;
    std::string m_name;
};

} // namespace imp_verilog_sim
