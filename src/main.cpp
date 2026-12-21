#include <csignal>
#include <cstdlib>
#include <iostream>
#include <thread>

#include "args.hpp"
#include "terminal.hpp"

using namespace std::chrono_literals;

int main(int argc, char *argv[])
{
    if (argc <= 1)
    {
        std::cout << "usage: " << argv[0] << " <minutes> [OPTIONS]\n";
        std::cout << "run with --help if you need help.\n";
        return EXIT_FAILURE;
    }

    Options options = parse_args(argc, argv);
    if (options.error)
    {
        return EXIT_FAILURE;
    }

    if (options.version)
    {
        std::cout << VERSION << std::endl;
        return EXIT_SUCCESS;
    }

    if (options.help)
    {
        std::cout << "tick is a minimal terminal timer utility for working.\n";
        std::cout << "i made it instead of doing my homework.\n";
        return EXIT_SUCCESS;
    }

    TerminalTimer terminal(options.minutes * 60);
    terminal.start();

    return EXIT_SUCCESS;
}
