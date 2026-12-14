#include "cfamily.h"
#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
int main(void) {
    int32_t out = 0;
    CHECK(cf_add_i32(20,22,&out) && out == 42);
    CHECK(!cf_add_i32(INT32_MAX,1,&out));
    CHECK(!cf_add_i32(INT32_MIN,-1,&out));
    CHECK(!cf_add_i32(1,2,0));
    CHECK(cf_checksum((const uint8_t *)"hello",5) == UINT32_C(0x4f9f2cab));
    CHECK(cf_checksum(0,0) == UINT32_C(2166136261));
    CHECK(cf_checksum(0,1) == 0);
    CHECK(cf_mul_i32(-6,7,&out) && out == -42);
    CHECK(!cf_mul_i32(INT32_MIN,-1,&out) && out == -42);
    CHECK(!cf_mul_i32(INT32_MAX,2,&out) && out == -42);
    CHECK(!cf_mul_i32(2,2,0));
    CHECK(cf_mul_i32(INT32_MIN,1,&out) && out == INT32_MIN);
    CHECK(cf_mul_i32(INT32_MIN,0,&out) && out == 0);
    return 0;
}
