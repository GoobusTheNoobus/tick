#include <charconv>
#include <iostream>
#include <string>

struct Options
{
    int minutes{0};
    bool help{false};

    // shame on c++ for not adding a Result<T, E> like Rust
    bool error{false};
};

inline Options parse_args(int argc, char *argv[])
{
    Options options;
    for (int i = 1; i < argc; ++i)
    {
        auto arg = std::string(argv[i]);
        if (arg == "--help")
        {
            options.help = true;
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
