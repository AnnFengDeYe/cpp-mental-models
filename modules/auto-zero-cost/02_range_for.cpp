#include <iostream>
#include <vector>
#include <string>

int main() {
    std::vector<std::string> sentences = {
        "Modern C++ emphasizes zero-overhead abstractions",
        "Avoid unnecessary heap allocations in hot loops",
        "Always benchmark with compiler optimizations on"
    };

    for (auto item : sentences) {
        item = "Modified";
    }
    std::cout << "[auto]        " << sentences[0] << '\n';

    for (auto& item : sentences) {
        item += "!";
    }
    std::cout << "[auto&]       " << sentences[0] << '\n';

    for (const auto& item : sentences) {
        std::cout << "[const auto&] " << item << '\n';
    }
    return 0;
}
