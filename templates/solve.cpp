#include <iostream>
#include <string>
#include <vector>

using Lines = std::vector<std::string>;

std::string part1(const Lines&) {
    return "TODO";
}

std::string part2(const Lines&) {
    return "TODO";
}

int main() {
    Lines lines;
    for (std::string line; std::getline(std::cin, line);) {
        lines.push_back(line);
    }

    std::cout << "Part 1: " << part1(lines) << '\n';
    std::cout << "Part 2: " << part2(lines) << '\n';
}
