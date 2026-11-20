#include "simulator.h"

#include <cstdio>
#include <cstdlib>
#include <string_view>
#include <print>
#include <variant>

int main(int argc, char** argv)
{
    std::string_view traceFile;
    std::string_view binaryFile;
    bool help = false;
    bool traceFlash = false;
    bool traceRam = false;

    struct Argument
    {
        std::string_view arg;
        std::variant<std::string_view*, bool*> ptr;
    };
    const auto arguments = std::to_array<Argument>({
        {"--trace", &traceFile},
        {"--trace-flash", &traceFlash},
        {"--trace-ram", &traceRam},
        {"-h", &help},
        {"--help", &help}
    });

    try
    {
        for (int i = 1; i < argc; ++i)
        {
            std::string_view arg = argv[i];

            if (arg.starts_with("-"))
            {
                bool match = false;
                for (const auto& argument : arguments)
                {
                    if (std::holds_alternative<bool*>(argument.ptr))
                    {
                        if (arg == argument.arg)
                        {
                            *std::get<bool*>(argument.ptr) = true;
                            match = true;
                            break;
                        }
                    }
                    else if (std::holds_alternative<std::string_view*>(argument.ptr))
                    {
                        auto ptr = std::get<std::string_view*>(argument.ptr);
                        if (arg == argument.arg)
                        {
                            if (i + 1 == argc)
                            {
                                throw std::invalid_argument(std::format("Missing value for argument: {}", arg));
                            }
                            *ptr = argv[++i];
                            match = true;
                            break;
                        }
                        else if (arg.starts_with(argument.arg) && arg.size() > argument.arg.size() && arg[argument.arg.size()] == '=')
                        {
                            *ptr = arg.substr(argument.arg.size() + 1);
                            match = true;
                            break;
                        }
                    }
                }

                if (!match)
                {
                    throw std::invalid_argument(std::format("Invalid argumnet: {}", arg));
                }
            }
            else
            {
                binaryFile = arg;
            }
        }

        if (help)
        {
            std::println("Usage: imp-verilog-sim [--trace=FILE] [--trace-flash] [--trace-ram] BINARY");
            return EXIT_SUCCESS;
        }

        if (binaryFile.empty())
        {
            throw std::invalid_argument("Missing argument");
        }

        imp_verilog_sim::Simulator simulator(binaryFile, traceFile, traceFlash, traceRam);
        simulator.run();
        return EXIT_SUCCESS;
    }
    catch (const std::exception& exception)
    {
        std::println(stderr, "Caught exception: {}", exception.what());
        return EXIT_FAILURE;
    }
}
