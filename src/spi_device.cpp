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

SpiDevice::SpiDevice(std::string_view name, Vtop& top, unsigned char& ssPin, std::size_t size, Type type, bool verbose)
    : m_top(top)
    , m_ssPin(ssPin)
    , m_type(type)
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
        m_state = State::Init;
        m_command = 0;
        m_address = 0;
        m_byte = 0;
        m_cycle = 0;
        m_lastSck = 0;
        return;
    }

    bool posEdge = !m_lastSck && m_top.spi_sck;
    bool negEdge = m_lastSck && !m_top.spi_sck;

    switch (m_state)
    {
        case State::Init:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0xF)
                {
                    std::println(stderr, "{}: Invalid SPI pin direction", m_name);
                    m_state = State::Fail;
                }
                else if (m_type == Type::PSRAM)
                {
                    m_command = (m_top.spi_sio_out & 0xF) << 4;
                    m_state = State::Command1;
                }
                else
                {
                    m_command = s_readCommand;
                    m_address = (m_top.spi_sio_out & 0xF) << 20;
                    m_state = State::Address1;
                }
            }
            break;

        case State::Command1:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0xF)
                {
                    std::println(stderr, "{}: Invalid SPI pin direction", m_name);
                    m_state = State::Fail;
                }
                else
                {
                    m_command |= m_top.spi_sio_out & 0xF;
                    if (m_command != s_readCommand && m_command != s_writeCommand)
                    {
                        std::println(stderr, "{}: Invalid SPI command: 0x{:02X}", m_name, m_command);
                        m_state = State::Fail;
                    }
                    else
                    {
                        m_state = State::Address0;
                    }
                }
            }
            break;

        case State::Address0:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0xF)
                {
                    throw std::runtime_error("Invalid SPI direction");
                }
                m_address |= (m_top.spi_sio_out & 0xF) << 20;
                m_state = State::Address1;
            }
            break;

        case State::Address1:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0xF)
                {
                    throw std::runtime_error("Invalid SPI direction");
                }
                m_address |= (m_top.spi_sio_out & 0xF) << 16;
                m_state = State::Address2;
            }
            break;

        case State::Address2:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0xF)
                {
                    throw std::runtime_error("Invalid SPI direction");
                }
                m_address |= (m_top.spi_sio_out & 0xF) << 12;
                m_state = State::Address3;

            }
            break;

        case State::Address3:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0xf)
                {
                    throw std::runtime_error("Invalid SPI directionn");
                }
                m_address |= (m_top.spi_sio_out & 0xF) << 8;
                m_state = State::Address4;
            }
            break;

        case State::Address4:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0xf)
                {
                    throw std::runtime_error("Invalid SPI directionn");
                }
                m_address |= (m_top.spi_sio_out & 0xF) << 4;
                m_state = State::Address5;
            }
            break;

        case State::Address5:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0xf)
                {
                    throw std::runtime_error("Invalid SPI directionn");
                }
                m_address |= m_top.spi_sio_out & 0xF;
                if (m_command == s_writeCommand)
                {
                    m_state = State::Write0;
                }
                else if (m_type == Type::Flash)
                {
                    m_state = State::Mode0;
                }
                else
                {
                    m_state = State::Wait0;
                }
            }
            break;

         case State::Mode0:
            if (posEdge)
            {
                if ((m_top.spi_sio_oe & 0x03) != 0x3)
                {
                    throw std::runtime_error("Invalid SPI directionn");
                }
                if ((m_top.spi_sio_out & 0x03) != 0x2)
                {
                    throw std::runtime_error("Invalid mode bits");
                }
                m_state = State::Mode1;
            }
            break;

         case State::Mode1:
            if (posEdge)
            {
                m_state = State::Wait0;
            }
            break;

         case State::Wait0:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0)
                {
                   throw std::runtime_error("Invalid SPI direction");
                }
                m_state = State::Wait1;
            }
            break;

         case State::Wait1:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0)
                {
                   throw std::runtime_error("Invalid SPI direction");
                }
                m_state = State::Wait2;
            }
            break;

         case State::Wait2:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0)
                {
                   throw std::runtime_error("Invalid SPI direction");
                }
                m_state = State::Wait3;
            }
            break;

         case State::Wait3:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0)
                {
                   throw std::runtime_error("Invalid SPI direction");
                }
                m_state = State::Read0;
            }
            break;

         case State::Read0:
            if (negEdge)
            {
                if (m_top.spi_sio_oe != 0)
                {
                    throw std::runtime_error("Invalid SPI direction");
                }

                if (m_address >= m_memory.size())
                {
                   throw std::runtime_error(std::format("Address out of range: 0x{:06X}", m_address));
                }

                m_top.spi_sio_in = m_memory.at(m_address) >> 4;
            }
            if (posEdge)
            {
                m_state = State::Read1;
            }
            break;

         case State::Read1:
            if (negEdge)
            {
                if (m_top.spi_sio_oe != 0)
                {
                   throw std::runtime_error("Invalid SPI direction");
                }
                
                m_top.spi_sio_in = m_memory.at(m_address) & 0x0F;

                if (m_verbose)
                {
                    std::println("{} R 0x{:06X} 0x{:02X}", m_name, m_address, m_memory.at(m_address));
                }

                m_address++;
            }
            if (posEdge)
            {
                m_state = State::Read0;
            }
            break;

        case State::Write0:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0xF)
                {
                   throw std::runtime_error("Invalid SPI direction");
                }
                if (m_address >= m_memory.size())
                {
                   throw std::runtime_error(std::format("Address out of range: 0x{:06X}", m_address));
                }

                m_byte = m_top.spi_sio_out << 4;
                m_state = State::Write1;
            }
            break;

        case State::Write1:
            if (posEdge)
            {
                if (m_top.spi_sio_oe != 0xF)
                {
                   throw std::runtime_error("Invalid SPI direction");
                }
                if (m_address >= m_memory.size())
                {
                   throw std::runtime_error(std::format("Address out of range: 0x{:06X}", m_address));
                }

                m_byte |= m_top.spi_sio_out & 0xF;

                m_memory.at(m_address) = m_byte;

                if (m_verbose)
                {
                    std::println("{} W 0x{:06X} 0x{:02X}", m_name, m_address, m_byte);
                }

                m_state = State::Write0;
                m_address++;
            }
            break;

        case State::Fail:
            break;


    }

   
    m_lastSck = m_top.spi_sck;
}

} // namespace imp_verilog_sim
