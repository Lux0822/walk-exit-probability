#include "walk/command.hpp"
#include <charconv>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string_view>

namespace {
constexpr auto usage = "Usage: walk simulate|compare MAP [--trials N] [--seed N] [--budget N]\n"
                       "       walk reference MAP\n";

std::uint64_t number(std::string_view text) {
    std::uint64_t value = 0;
    const auto end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end)
        throw std::invalid_argument("Expected an unsigned integer: " + std::string(text));
    return value;
}

walk::Settings options(int argc, char** argv) {
    walk::Settings settings;
    std::set<std::string> seen;
    for (int i = 3; i < argc; i += 2) {
        std::string flag = argv[i];
        if (i + 1 == argc) throw std::invalid_argument("Missing value for " + flag);
        if (!seen.insert(flag).second) throw std::invalid_argument("Duplicate option: " + flag);
        auto value = number(argv[i + 1]);
        if (flag == "--trials") settings.trials = value;
        else if (flag == "--seed") settings.seed = value;
        else if (flag == "--budget") settings.step_budget = value;
        else throw std::invalid_argument("Unknown option: " + flag);
    }
    return settings;
}
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        std::cout << usage;
        return 0;
    }
    if (argc < 3) {
        std::cerr << usage;
        return 2;
    }
    try {
        if (std::string_view(argv[1]) == "reference" && argc > 3)
            throw std::invalid_argument("Reference mode takes only a map");
        auto command = walk::make_command(argv[1], options(argc, argv));
        std::ifstream input(argv[2]);
        if (!input) throw std::runtime_error("Cannot open map: " + std::string(argv[2]));
        auto grid = walk::Grid::read(input);
        std::cout << std::setprecision(12);
        command->run(grid, std::cout);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
