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

#include <format>
#include <fstream>
#include <print>
#include <stdexcept>

namespace imp_verilog_sim
{

SpiDevice::SpiDevice(std::string_view name, Vtop& top, unsigned char& ssPin, std::size_t size, bool writable, bool verbose)
    : m_top(top)
    , m_ssPin(ssPin)
    , m_writable(writable)
    , m_verbose(verbose)
    , m_memory(size)
    , m_name(name)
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
    if (m_ssPin)
    {
        if (m_printing)
        {
            std::print("\n");
            m_printing = false;
        }
        m_command = 0;
        m_address = 0;
        m_byte = 0;
        m_cycle = 0;
        m_lastSck = 0;
        return;
    }

    if (!m_lastSck && m_top.spi_sck)
    {
        // Positive clock edge

        if (m_cycle < 8)
        {
            // Command states
            if (m_top.spi_sio_oe != 0x1)
            {
                throw std::runtime_error(std::format("invalid output enable (oe=0x{:x}, cycle={})", m_top.spi_sio_oe, m_cycle));
            }
            m_command |= (m_top.spi_sio_out & 0x01) << (7 - m_cycle);

            if (m_cycle == 7)
            {
                if (!m_writable && m_command == s_writeCommand)
                {
                    throw std::runtime_error(std::format("Invalid SPI command: 0x{:02X}", m_command));
                }
                if (m_command != s_writeCommand && m_command != s_readCommand)
                {
                    throw std::runtime_error(std::format("Invalid SPI command: 0x{:02X}", m_command));
                }
            }
        }
        else if (m_cycle >= 8 && m_cycle < 14)
        {
            // Address states
            if (m_top.spi_sio_oe != 0xF)
            {
                throw std::runtime_error(std::format("Invalid output enable (oe=0x{:X}, cycle={})", m_top.spi_sio_oe, m_cycle));
            }
            m_address |= static_cast<std::uint32_t>(m_top.spi_sio_out) << (20 - (m_cycle - 8) * 4);

            if (m_cycle == 13)
            {
                /*
                if (m_address > m_memory.size())
                {
                    throw std::runtime_error(std::format("Address out of range: 0x{:06X}", m_address));
                }
                */

                if (m_verbose)
                {
                    std::print("{}: {} {:06x}", m_name, m_command == s_writeCommand ? 'W' : 'R', m_address);
                    m_printing = true;
                }
            }
        }
        else if (m_command == s_writeCommand)
        {
            if (m_command == s_writeCommand)
            {
                if (m_top.spi_sio_oe != 0xF)
                {
                    throw std::runtime_error(std::format("Invalid output enable (oe=0x{:X}, cycle={})", m_top.spi_sio_oe, m_cycle));
                }

                if (m_cycle % 2 == 0)
                {
                    m_byte = m_top.spi_sio_out << 4;
                }
                else
                {
                    m_byte |= m_top.spi_sio_out;

                    if (m_verbose)
                    {
                        std::print(" {:02X}", m_byte);
                    }

                    m_memory[m_address % m_memory.size()] = m_byte;
                    m_address++;
                }
            }
        }
    
        m_cycle++;
    }
    else if (m_lastSck && !m_top.spi_sck)
    {
        if (m_command == s_readCommand && m_cycle > 19)
        {
            if (m_top.spi_sio_oe != 0)
            {
                throw std::runtime_error(std::format("Invalid output enable (oe=0x{:X}, cycle={})", m_top.spi_sio_oe, m_cycle));
            }

            auto byte = m_memory[m_address % m_memory.size()];
            if (m_cycle % 2 == 0)
            {
                m_top.spi_sio_in = (byte >> 4) & 0xF;
            }
            else
            {
                if (m_verbose)
                {
                    std::print(" {:02X}", byte);
                }

                m_top.spi_sio_in = byte & 0xF;
                m_address++;
            }
        }
    }

    m_lastSck = m_top.spi_sck;
}

} // namespace imp_verilog_sim
