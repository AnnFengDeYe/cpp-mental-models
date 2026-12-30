#include <iostream>
#include <vector>

template <typename Range, typename Value>
void fill_all(Range&& range, const Value& v) {
    for (auto&& item : range) {
        item = v;
    }
}

int main() {
    std::vector<int> nums = {0, 0, 0};
    std::vector<bool> flags = {false, false, false};

    fill_all(nums, 42);
    fill_all(flags, true);

    for (int n : nums) std::cout << n << ' ';
    std::cout << '\n';
    for (bool f : flags) std::cout << f << ' ';
    std::cout << '\n';
}
