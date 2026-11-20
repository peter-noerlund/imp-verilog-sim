#pragma once

#include <cstdint>
#include <filesystem>
#include <span>
#include <vector>

struct Vtop;

namespace imp_verilog_sim
{

class Simulator
{
public:
    explicit Simulator(const std::filesystem::path& filename, const std::filesystem::path& traceFile = {}, bool traceFlash = false, bool traceRam = false);

    void run();

private:
    std::filesystem::path m_filename;
    std::filesystem::path m_traceFile;
    bool m_traceFlash;
    bool m_traceRam;
};

} // namespace imp_verilog_sim
