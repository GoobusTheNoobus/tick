#include <csignal>
#include <iostream>

constexpr char ENTER_ALT_TERMINAL[]{"\033[?1049h"};
constexpr char EXIT_ALT_TERMINAL[]{"\033[?1049l"};
constexpr char CLEAR_TERMINAL[]{"\033[2J\033[H"};
constexpr char CLEAR_SCROLLBACK[]{"\033[3J"};

inline volatile std::sig_atomic_t interrupted = 0;

inline void handle_sigint(int)
{
    interrupted = 1;
}

// we use RAII, since we don't want to accidentally leave the user in alternate
// terminal if they terminate the program. the destructor of this class will
// always run when the program ends.
class TerminalTimer
{
  public:
    // we don't allow accidental copy
    TerminalTimer(const TerminalTimer &) = delete;
    TerminalTimer &operator=(const TerminalTimer &) = delete;

    TerminalTimer(int lifetime_s) : lifetime_s(lifetime_s)
    {
        std::signal(SIGINT, handle_sigint);
        std::signal(SIGTERM, handle_sigint);
        std::cout << ENTER_ALT_TERMINAL << CLEAR_TERMINAL << std::flush;
    }
    ~TerminalTimer()
    {
        std::cout << EXIT_ALT_TERMINAL << std::flush;
        std::cout << "exiting...\n";
    }

    void start();

  private:
    double lifetime_s;
};
