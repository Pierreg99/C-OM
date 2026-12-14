#import <Foundation/Foundation.h>
#include <array>
#include <numeric>
int main() {
    @autoreleasepool {
        std::array<int,2> a{20,22};
        int n = std::accumulate(a.begin(),a.end(),0);
        NSLog(@"Objective-C++: %d", n);
        return n == 42 ? 0 : 1;
    }
}
