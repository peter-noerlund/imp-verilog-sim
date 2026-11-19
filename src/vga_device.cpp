#include "vga_device.h"

#include "interface.h"

#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wpedantic"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif // __GNUC__

#include "Vtop.h"

#ifdef __GNUC__
#pragma GCC diagnostic pop
#endif // __GNUC__

#include <print>

namespace imp_verilog_sim
{

VgaDevice::VgaDevice(const Vtop& top, const Config& hConfig, const Config& vConfig, Interface& interface)
    : m_top(top)
    , m_hConfig(hConfig)
    , m_vConfig(vConfig)
    , m_interface(interface)
    , m_hSyncOn(hConfig.polarity == Polarity::Negative ? 0 : 1)
    , m_hSyncOff(hConfig.polarity == Polarity::Negative ? 1 : 0)
    , m_vSyncOn(vConfig.polarity == Polarity::Negative ? 0 : 1)
    , m_vSyncOff(vConfig.polarity == Polarity::Negative ? 1 : 0)
    , m_hSize(hConfig.pixels + hConfig.frontPorch + hConfig.syncTime + hConfig.backPorch)
    , m_vSize(vConfig.pixels + vConfig.frontPorch + vConfig.syncTime + vConfig.backPorch)
    , m_pixels(m_hConfig.pixels * m_hConfig.pixels)
{
}

void VgaDevice::eval()
{
    if (!m_top.rst_n)
    {
        m_lastClk = 0;
        m_lastVSync = 0;
        m_lastHSync = 0;
        m_hPos = 0;
        m_vPos = 0;
        return;
    }

    if (m_lastClk & !m_top.clk)
    {
        m_hPos = (m_hPos + 1) % m_hSize;;

        if (m_lastHSync == m_hSyncOff && m_top.vga_hsync == m_hSyncOn)
        {
            std::println("HSYNC");

            m_hPos = m_hConfig.pixels + m_hConfig.frontPorch;
            m_vPos = (m_vPos + 1) % m_vSize;

            if (m_vPos == 0)
            {
                m_interface.setPixels(m_pixels);
            }
        }

        if (m_lastVSync == m_vSyncOff && m_top.vga_vsync == m_vSyncOn)
        {
            std::println("VSYNC");

            m_vPos = m_vConfig.pixels + m_vConfig.frontPorch;
        }

        if (m_hPos < m_hConfig.pixels && m_vPos < m_vConfig.pixels)
        {
            std::uint8_t pixel = (m_top.vga_red << 4) | (m_top.vga_green << 2) | m_top.vga_blue;
            m_pixels.at(m_vPos * m_hConfig.pixels + m_hPos) = pixel;
        }

        m_lastVSync = m_top.vga_vsync;
        m_lastHSync = m_top.vga_hsync;
    }

    
    m_lastClk = m_top.clk;
}

} // namespace imp_verilog_sim
