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
    explicit Simulator(const std::filesystem::path& filename);

    void run();

private:
    std::filesystem::path m_filename;
};

} // namespace imp_verilog_sim
