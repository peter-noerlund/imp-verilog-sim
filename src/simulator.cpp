#include "simulator.h"

#include "interface.h"
#include "spi_device.h"
#include "vga_device.h"

#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wpedantic"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif // __GNUC__

#include "Vtop.h"

#include <verilated.h>

#ifdef __GNUC__
#pragma GCC diagnostic pop
#endif // __GNUC__

namespace imp_verilog_sim
{

Simulator::Simulator(const std::filesystem::path& filename)
    : m_filename(filename)
{
}

void Simulator::run()
{
    Vtop top;

    SpiDevice flash(top, top.spi_flash_ss_n, 16 * 1024 * 1024, false);
    flash.load(m_filename);

    SpiDevice psram(top, top.spi_psram_ss_n, 8 * 1024 * 1024, true);

    Interface interface;

    VgaDevice vga(
            top,
            VgaDevice::Config{1024, VgaDevice::Polarity::Negative, 24, 136, 160},
            VgaDevice::Config{ 768, VgaDevice::Polarity::Negative, 3, 6, 29},
            interface
    );

    top.rst_n = 0;

    int initCounter = 0;

    while (true)
    {
        top.clk ^= 1;
        top.eval();

        flash.eval();
        psram.eval();
        vga.eval();

        if (++initCounter == 4)
        {
            top.rst_n = 1;
        }
    }
}

} // namespace imp_verilog_sim
