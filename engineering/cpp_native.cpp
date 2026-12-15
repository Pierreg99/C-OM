// C++20: RAII, generic algorithms, and deterministic threads.
#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <memory>
#include <numeric>
#include <thread>
#include <vector>

struct Resource {
    int& released;
    explicit Resource(int& count) : released(count) {}
    ~Resource() { ++released; }
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
};

template<class T>
T sum_of(const std::vector<T>& values) {
    return std::accumulate(values.begin(), values.end(), T{});
}

int main() {
    int released = 0;
    try {
        auto resource = std::make_unique<Resource>(released);
        throw 42;
    } catch (int value) {
        if (value != 42) return 1;
    }
    if (released != 1) return 2;
    std::vector<int> numbers{7, 3, 11, 21};
    std::sort(numbers.begin(), numbers.end());
    if (numbers.front() != 3 || sum_of(numbers) != 42) return 3;
    if (sum_of(std::vector<double>{0.25, 0.5}) != 0.75) return 4;
    std::atomic<int> counter{0};
    {
        std::jthread a([&] { for (int i=0; i<1000; ++i) counter.fetch_add(1); });
        std::jthread b([&] { for (int i=0; i<1000; ++i) counter.fetch_add(1); });
    }
    if (counter.load() != 2000) return 5;
    return 0;
}
