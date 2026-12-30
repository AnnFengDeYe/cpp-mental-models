#include <type_traits>

template <typename T>
T f_val(T param) {
    return param;
}

template <typename T>
T& f_ref(T& param) {
    return param;
}

void test_equivalence() {
    int arr[5] = {1, 2, 3, 4, 5};
    const int val = 10;

    auto x1 = arr;
    auto x2 = val;

    static_assert(std::is_same_v<decltype(x1), int*>);
    static_assert(std::is_same_v<decltype(f_val(arr)), int*>);

    static_assert(std::is_same_v<decltype(x2), int>);
    static_assert(std::is_same_v<decltype(f_val(val)), int>);

    auto& y1 = arr;
    auto& y2 = val;

    static_assert(std::is_same_v<decltype(y1), int(&)[5]>);
    static_assert(std::is_same_v<decltype(f_ref(arr)), int(&)[5]>);

    static_assert(std::is_same_v<decltype(y2), const int&>);
    static_assert(std::is_same_v<decltype(f_ref(val)), const int&>);

    f_val(arr);
    f_val(val);
    f_ref(arr);
    f_ref(val);
}
