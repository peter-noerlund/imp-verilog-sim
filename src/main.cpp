#include "simulator.h"

#include <cstdio>
#include <cstdlib>
#include <print>

int main(int argc, char** argv)
{
	if (argc < 2)
	{
		std::println(stderr, "Usage: imp-verilog-sim BINARY");
        return EXIT_FAILURE;
    }

    try
    {
        imp_verilog_sim::Simulator simulator(argv[1]);
        simulator.run();
        return EXIT_SUCCESS;
    }
    catch (const std::exception& exception)
    {
        std::println(stderr, "Caught exception: {}", exception.what());
        return EXIT_FAILURE;
    }
}
