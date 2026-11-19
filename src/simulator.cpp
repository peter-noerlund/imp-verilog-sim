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
#include <verilated_vcd_c.h>

#ifdef __GNUC__
#pragma GCC diagnostic pop
#endif // __GNUC__

#include <chrono>
#include <memory>

namespace imp_verilog_sim
{

Simulator::Simulator(const std::filesystem::path& filename, const std::filesystem::path& traceFile)
    : m_filename(filename)
    , m_traceFile(traceFile)
{
}

void Simulator::run()
{
    using namespace std::chrono_literals;

    Vtop top;
    top.rst_n = 0;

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

    std::unique_ptr<VerilatedVcdC> vcd;
    std::unique_ptr<VerilatedContext> context;
    if (!m_traceFile.empty())
    {
        Verilated::traceEverOn(true);

        vcd = std::make_unique<VerilatedVcdC>();
        top.trace(vcd.get(), 99);

        vcd->open(m_traceFile.c_str());

        context = std::make_unique<VerilatedContext>();
        context->timeunit(9);       // ns
        context->timeprecision(12); // ps
    }

    int initCounter = 0;

    while (true)
    {
        if (vcd)
        {
            context->timeInc(7692);
        }

        top.clk ^= 1;
        top.eval();

        flash.eval();
        psram.eval();
        vga.eval();

        if (++initCounter == 4)
        {
            top.rst_n = 1;
        }

        if (vcd)
        {
            vcd->dump(context->time());
        }
    }
}

} // namespace imp_verilog_sim
