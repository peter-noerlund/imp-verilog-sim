#pragma once

#include <cstdint>
#include <limits>
#include <vector>

struct Vtop;

namespace imp_verilog_sim
{

class Interface;

class VgaDevice
{
public:
    enum class Polarity : int
    {
        Negative = -1,
        Positive = 1
    };

    struct Config
    {
        unsigned int pixels;
        Polarity polarity;
        unsigned int frontPorch;
        unsigned int syncTime;
        unsigned int backPorch;
    };

    VgaDevice(const Vtop& top, const Config& hConfig, const Config& vConfig, Interface& interface);

    void eval();

private:
    const Vtop& m_top;
    Config m_hConfig;
    Config m_vConfig;
    Interface& m_interface;
    unsigned char m_hSyncOn;
    unsigned char m_hSyncOff;
    unsigned char m_vSyncOn;
    unsigned char m_vSyncOff;
    unsigned int m_hSize;
    unsigned int m_vSize;
    
    unsigned char m_lastClk = 0;
    unsigned char m_lastVSync = 0;
    unsigned char m_lastHSync = 0;
    unsigned int m_vPos = 0;
    unsigned int m_hPos = 0;
    std::vector<std::uint8_t> m_pixels;
};

} // namespace imp_verilog_sim

