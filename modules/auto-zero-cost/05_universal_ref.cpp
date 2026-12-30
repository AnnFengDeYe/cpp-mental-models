#include <iostream>
#include <vector>
#include <string>
#include <ranges>
#include <type_traits>

template <typename T>
void print_type() {
    if constexpr (std::is_same_v<T, std::string&>)    std::cout << "std::string&";
    else if constexpr (std::is_same_v<T, const int&>) std::cout << "const int&";
    else if constexpr (std::is_same_v<T, int&&>)      std::cout << "int&&";
    else                                              std::cout << "other";
}

template <typename Range>
void process(Range&& range) {
    bool printed_type = false;
    std::cout << "\n  decltype(item): ";

    for (auto&& item : range) {
        if (!printed_type) {
            print_type<decltype(item)>();
            printed_type = true;
            std::cout << "\n  values: ";
        }
        std::cout << item << " ";
    }
    std::cout << "\n\n";
}

int main() {
    std::vector<std::string> vec = {"a", "b", "c"};
    std::cout << "[Lvalue elements] vec";
    process(vec);

    const std::vector<int> cvec = {1, 2, 3};
    std::cout << "[Const lvalue elements] cvec";
    process(cvec);

    auto gen = [] {
        return std::views::iota(0, 3)
             | std::views::transform([](int i) { return i * 10; });
    };
    std::cout << "[Temporary elements] gen()";
    process(gen());
}
