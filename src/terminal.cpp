#include "terminal.hpp"
#include <chrono>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <sys/ioctl.h>
#include <thread>
#include <unistd.h>
#include <vector>

using namespace std::chrono_literals;

namespace
{

struct TerminalSize
{
    size_t rows, cols;
};

TerminalSize get_terminal_size()
{
    winsize ws{};
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

    return {ws.ws_row, ws.ws_col};
}

// clang-format off
constexpr char ASCII_COLON[7][10]{
    "   ___   ", 
    "  |   |  ", 
    "  |___|  ", 
    "   ___   ", 
    "  |   |  ", 
    "  |___|  ", 
    "         ", 
};

constexpr char ASCII_0[7][10]{
    " _______ ",
    "|  _    |",
    "| | |   |",
    "| | |   |",
    "| |_|   |",
    "|       |",
    "|_______|",
};

constexpr char ASCII1[7][10]{
    "  ____   ",
    " |    |  ",
    "  |   |  ", 
    "  |   |  ",
    "  |   |  ",
    "  |   |  ",
    "  |___|  ",
};

constexpr char ASCII2[7][10] {
    " _______ ",
    "|       |",
    "|____   |",
    " ____|  |",
    "| ______|",
    "| |_____", 
    "|_______|",
};

constexpr char ASCII3[7][10] {
    " _______ ",
    "|       |",
    "|___    |",
    " ___|   |",
    "|___    |",
    " ___|   |",
    "|_______|",
};

constexpr char ASCII4[7][10] {
    " _   ___ ",
    "| | |   |",
    "| |_|   |",
    "|       |",
    "|___    |",
    "    |   |",
    "    |___|"
};


constexpr char ASCII5[7][10] {
    " _______ ",
    "|       |",
    "|   ____|",
    "|  |____ ",
    "|_____  |",
    " _____| |",
    "|_______|",
};

constexpr char ASCII6[7][10] {
    " ___     ",
    "|   |    ",
    "|   |___ ",
    "|    _  |",
    "|   | | |",
    "|   |_| |",
    "|_______|",
};

constexpr char ASCII7[7][10] {
    " _______ ",
    "|       |",
    "|___    |",
    "    |   |",
    "    |   |",
    "    |   |",
    "    |___|",
};

constexpr char ASCII8[7][10] {
    "  _____  ",
    " |  _  | ",
    " | |_| | ",
    "|   _   |",
    "|  | |  |",
    "|  |_|  |",
    "|_______|",
};

constexpr char ASCII9[7][10] {
    " _______ ",
    "|  _    |",
    "| | |   |",
    "| |_|   |",
    "|___    |",
    "    |   |",
    "    |___|",
};

// clang-format on

} // namespace

void TerminalTimer::start()
{
    auto last_iter = std::chrono::steady_clock::now();

    while (lifetime_s > 0)
    {
        // clear every tick
        std::cout << CLEAR_TERMINAL << CLEAR_SCROLLBACK << std::flush;

        if (interrupted)
        {
            break;
        }

        auto this_iter = std::chrono::steady_clock::now();
        std::chrono::duration<double> delta_dur = this_iter - last_iter;
        double delta = delta_dur.count();

        last_iter = this_iter;

        lifetime_s -= delta;
        int time = lifetime_s;

        std::ostringstream ss;

        int hours = time / 3600;
        time -= hours * 3600;

        int minutes = time / 60;
        time -= minutes * 60;

        int seconds = time;

        // add an extra 0 in front if hours is single digit
        hours < 10 ? (ss << '0' << hours) : (ss << hours);
        ss << ":";

        // same for munutes
        minutes < 10 ? (ss << '0' << minutes) : (ss << minutes);
        ss << ":";

        // same for seconds
        seconds < 10 ? (ss << '0' << seconds) : (ss << seconds);

        std::string text = ss.str();
        std::string rows[7];

        for (char c : text)
        {

            for (int row = 0; row < 7; ++row)
            {
                const char *row_text = nullptr;
                switch (c)
                {
                case ':':
                    row_text = ASCII_COLON[row];
                    break;
                case '1':
                    row_text = ASCII1[row];
                    break;
                case '2':
                    row_text = ASCII2[row];
                    break;
                case '3':
                    row_text = ASCII3[row];
                    break;
                case '4':
                    row_text = ASCII4[row];
                    break;
                case '5':
                    row_text = ASCII5[row];
                    break;
                case '6':
                    row_text = ASCII6[row];
                    break;
                case '7':
                    row_text = ASCII7[row];
                    break;
                case '8':
                    row_text = ASCII8[row];
                    break;
                case '9':
                    row_text = ASCII9[row];
                    break;
                case '0':
                    row_text = ASCII_0[row];
                    break;
                }

                rows[row] += row_text;
                rows[row] += "  ";
            }
        }

        TerminalSize term_size = get_terminal_size();

        std::cout << std::string(term_size.rows / 2 - 3, '\n');

        for (const std::string &row : rows)
        {
            std::cout << std::string(
                             term_size.cols / 2 - std::size(rows[0]) / 2, ' ')
                      << row << std::endl;
        }

        std::this_thread::sleep_for(100ms);

        // determine center
    }
}
