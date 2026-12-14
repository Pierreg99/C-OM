#include "cfamily.h"
#include <array>
#include <iostream>
#include <numeric>
int main() {
    constexpr std::array<int, 3> samples{10, 12, 20};
    auto sum = std::accumulate(samples.begin(), samples.end(), 0);
    int32_t result{};
    if (!cf_add_i32(sum, 0, &result)) return 1;
    std::cout << "C++ Lab: " << result << '\n';
    return result == 42 ? 0 : 1;
}
