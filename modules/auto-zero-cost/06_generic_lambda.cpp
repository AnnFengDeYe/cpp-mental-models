#include <iostream>
#include <string>

int main() {
    auto add = [](auto a, auto b) {
        return a + b;
    };

    auto res1 = add(1, 2);
    auto res2 = add(1.5, 2.5);
    auto res3 = add(std::string("A"), "B");

    std::cout << "res1 (int)    : " << res1 << std::endl;
    std::cout << "res2 (double) : " << res2 << std::endl;
    std::cout << "res3 (string) : " << res3 << std::endl;
}
