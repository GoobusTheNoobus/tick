#include <charconv>
#include <cstddef>
#include <iostream>
#include <string>

constexpr char VERSION[]{"v0.1.0"};

struct Options
{
    int minutes{0};
    bool help{false};

    bool version{false};

    // shame on c++ for not adding a Result<T, E> like Rust
    bool error{false};
};

inline Options parse_args(int argc, char *argv[])
{
    Options options;
    for (int i = 1; i < argc; ++i)
    {
        auto arg = std::string(argv[i]);

        if (arg[0] == '-' && arg.size() > 1 && arg[1] != '-')
        {
            for (size_t i = 1; i < arg.size(); ++i)
            {
                switch (arg[i])
                {
                case 'h':
                    options.help = true;
                    break;
                case 'v':
                    options.version = true;
                    break;
                default:
                    std::cerr << "unexpected option '-" << arg[i] << "'\n";
                    options.error = true;
                }
            }
            continue;
        }

        if (arg == "--help")
        {
            options.help = true;
        }
        else if (arg == "--version")
        {
            options.version = true;
        }
        else
        {
            auto [ptr, err] = std::from_chars(
                arg.data(), arg.data() + arg.size(), options.minutes);

            if (err != std::errc{} || ptr != arg.data() + arg.size())
            {
                std::cerr << "unexpected option '" << arg << "'\n";
                options.error = true;
            }
        }
    }

    return options;
}
