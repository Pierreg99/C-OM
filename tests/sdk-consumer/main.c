#include <cfamily.h>
int main(void) {
    int32_t result = 0;
    return cf_mul_i32(6,7,&result) && result == 42 ? 0 : 1;
}
