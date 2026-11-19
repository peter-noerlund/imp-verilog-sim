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
    explicit Simulator(const std::filesystem::path& filename, const std::filesystem::path& traceFile = {});

    void run();

private:
    std::filesystem::path m_filename;
    std::filesystem::path m_traceFile;
};

} // namespace imp_verilog_sim
