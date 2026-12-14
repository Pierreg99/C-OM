#import <Foundation/Foundation.h>
int main(void) {
    @autoreleasepool {
        NSArray<NSNumber *> *values = @[@20, @22];
        NSInteger sum = 0;
        for (NSNumber *v in values) sum += v.integerValue;
        NSLog(@"Objective-C: %ld", (long)sum);
        return sum == 42 ? 0 : 1;
    }
}
