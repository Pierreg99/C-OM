#include "cfamily.h"
#include <inttypes.h>
#include <stdio.h>
int main(void) {
    int32_t value = 0;
    if (!cf_add_i32(20, 22, &value)) return 1;
    printf("C Lab: %" PRId32 "\n", value);
    return value == 42 ? 0 : 1;
}
