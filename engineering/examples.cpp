#include <array>
#include <cmath>
#include <iostream>
#include <numeric>
// Fixed-step game simulation; stop at world boundary.
struct Body { double x, velocity; };
void step(Body& b, double dt) {
    b.x += b.velocity * dt;
    if (b.x > 1.0) { b.x = 1.0; b.velocity = -b.velocity; }
}
int classify(const std::array<double,3>& input) {
    constexpr std::array<double,3> weights{0.5,-0.25,1.0};
    return std::inner_product(input.begin(),input.end(),weights.begin(),-0.1) >= 0.0;
}
int main() {
    Body b{0.9, 2.0};
    step(b,0.1);
    if (std::abs(b.x-1.0)>1e-9 || b.velocity!=-2.0) return 1;
    if (classify({1,0,1}) != 1 || classify({0,1,0}) != 0) return 2;
    std::cout << "game and linear inference checks passed\n";
    return 0;
}
