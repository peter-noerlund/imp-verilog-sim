#include "spi_device.h"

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


#include <fstream>
#include <stdexcept>

namespace imp_verilog_sim
{

SpiDevice::SpiDevice(Vtop& top, unsigned char& ssPin, std::size_t size, bool writable)
    : m_top(top)
    , m_ssPin(ssPin)
    , m_writable(writable)
    , m_memory(size)
{
}

void SpiDevice::load(const std::filesystem::path& filename)
{
    auto size = std::filesystem::file_size(filename);
    if (size > m_memory.size())
    {
        throw std::invalid_argument("File too large");
    }

    std::ifstream file;
    file.exceptions(std::ifstream::badbit | std::ifstream::failbit);
    file.open(filename);

    file.read(reinterpret_cast<char *>(m_memory.data()), size);
}

void SpiDevice::eval()
{
    // TODO
}

} // namespace imp_verilog_sim
