cmake_minimum_required(VERSION 3.14)

list(APPEND CMAKE_PREFIX_PATH ${CMAKE_CURRENT_SOURCE_DIR})

project(imp-verilog-sim LANGUAGES CXX)

find_package(verilator REQUIRED)
find_package(X11 REQUIRED)

add_executable(imp-verilog-sim
    src/main.cpp
    src/simulator.cpp
    src/spi_device.cpp
    src/vga_device.cpp
)
target_compile_features(imp-verilog-sim PRIVATE cxx_std_23)
target_include_directories(imp-verilog-sim PRIVATE src)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(imp-verilog-sim PRIVATE -Wall -W -Wextra -Wpedantic)
endif()
target_link_libraries(imp-verilog-sim PRIVATE X11::X11)

verilate(imp-verilog-sim
    TOP_MODULE top
    TRACE
    OPT_FAST "-O3 -march=native -flto -Wno-sign-compare -Wno-pedantic -Wno-unused-parameter -Wno-unused-variable"
    OPT_SLOW "-Wno-sign-compare -Wno-pedantic -Wno-unused-parameter -Wno-unused-variable"
    VERILATOR_ARGS -O3 -Wall -Wno-fatal -I${CMAKE_CURRENT_SOURCE_DIR}/../src --no-assert --x-assign fast --x-initial fast
    SOURCES
        rtl/top.sv
        imp-soc/src/tt_um_pchri03_imp_soc.v
        imp-soc/src/audio_device.sv
        imp-soc/src/cpu.sv
        imp-soc/src/dummy_device.sv
        imp-soc/src/input_device.sv
        imp-soc/src/memory_device.sv
        imp-soc/src/register_file.sv
        imp-soc/src/serv/rtl/serv_aligner.v
        imp-soc/src/serv/rtl/serv_alu.v
        imp-soc/src/serv/rtl/serv_bufreg.v
        imp-soc/src/serv/rtl/serv_bufreg2.v
        imp-soc/src/serv/rtl/serv_compdec.v
        imp-soc/src/serv/rtl/serv_ctrl.v
        imp-soc/src/serv/rtl/serv_csr.v
        imp-soc/src/serv/rtl/serv_decode.v
        imp-soc/src/serv/rtl/serv_immdec.v
        imp-soc/src/serv/rtl/serv_mem_if.v
        imp-soc/src/serv/rtl/serv_rf_if.v
        imp-soc/src/serv/rtl/serv_state.v
        imp-soc/src/serv/rtl/serv_top.v
        imp-soc/src/serv/servile/servile_arbiter.v
        imp-soc/src/soc.sv
        imp-soc/src/timer_device.sv
        imp-soc/src/vga_device.sv
        imp-soc/src/vga_memory.sv
        imp-soc/src/vga_renderer.sv
        imp-soc/src/vga_timing.sv
        imp-soc/src/wb_arbiter.sv
        imp-soc/src/wb_interconnect.sv
        imp-soc/src/write_aligner.sv
)
