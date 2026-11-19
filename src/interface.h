#pragma once

#include <atomic>
#include <cstdint>
#include <mutex>
#include <span>
#include <thread>
#include <vector>

namespace imp_verilog_sim
{

class Interface
{
public:
    Interface();
    ~Interface();

    void setPixels(std::span<const std::uint8_t> pixels);

private:
    void interfaceThread();
    void notify();

    std::thread m_thread;
    int m_writeFd = -1;
    int m_readFd = -1;
    bool m_stopping = false;
    bool m_repaint = false;

    std::mutex m_mutex;
    std::vector<std::uint8_t> m_pixels;
};

} // namespace imp_verilog_sim
