#include <type_traits>

int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    auto x = arr;
    auto& y = arr;
    static_assert(std::is_same_v<decltype(x), int*>);
    static_assert(std::is_same_v<decltype(y), int(&)[5]>);

    const int a = 10;
    auto b = a;
    const auto b2 = a;
    const int& cr = a;
    auto d = cr;
    decltype(cr) e = cr;
    static_assert(std::is_same_v<decltype(b), int>);
    static_assert(std::is_same_v<decltype(b2), const int>);
    static_assert(std::is_same_v<decltype(d), int>);
    static_assert(std::is_same_v<decltype(e), const int&>);

    const int* p = &a;
    auto q = p;
    auto& ref = a;
    static_assert(std::is_same_v<decltype(q), const int*>);
    static_assert(std::is_same_v<decltype(ref), const int&>);

    auto s = "Hello";
    static_assert(std::is_same_v<decltype(s), const char*>);
    s = "World";
    return 0;
}
