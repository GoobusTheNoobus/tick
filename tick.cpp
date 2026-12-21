#include <charconv>
#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>
#include <system_error>
#include <thread>

using namespace std::chrono_literals;

constexpr char ENTER_ALT_TERMINAL[]{"\033[?1049h"};
constexpr char EXIT_ALT_TERMINAL[]{"\033[?1049l"};
constexpr char CLEAR_TERMINAL[]{"\033[2J\033[H"};

int main(int argc, char *argv[]) {
  if (argc <= 1) {
    std::cout << "usage: " << argv[0] << " <minutes> [OPTIONS]\n";
    std::cout << "run with --help if you need help.\n";
    return EXIT_FAILURE;
  }

  struct Options {
    int minutes{0};
    bool help{false};
  } options;

  // parse arguments
  for (int i = 1; i < argc; ++i) {
    auto arg = std::string(argv[i]);
    if (arg == "--help") {
      options.help = true;
    } else {
      auto [ptr, err] =
          std::from_chars(arg.data(), arg.data() + arg.size(), options.minutes);

      if (err != std::errc{}) {
        std::cout << "invalid option '" << arg << "'";
        return EXIT_FAILURE;
      }
    }
  }

  if (options.help) {
    std::cout << "tick is a minimal terminal timer utility for working.\n";
    std::cout << "i made it instead of doing my homework.\n";
    return EXIT_SUCCESS;
  }

  std::cout << ENTER_ALT_TERMINAL;
  std::cout << CLEAR_TERMINAL << std::flush;

  std::this_thread::sleep_for(2000ms);

  std::cout << EXIT_ALT_TERMINAL << std::flush;

  return EXIT_SUCCESS;
}
