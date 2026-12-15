#include "cfamily.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
int LLVMFuzzerTestOneInput(const uint8_t *data,size_t size) {
    if(size<8) return 0;
    int32_t a,b,out=123;
    memcpy(&a,data,4); memcpy(&b,data+4,4);
    int64_t expected=(int64_t)a+b;
    int ok=cf_add_i32(a,b,&out);
    int fits=expected>=INT32_MIN && expected<=INT32_MAX;
    if(ok!=fits || (fits ? out!=(int32_t)expected : out!=123)) abort();
    out=123; expected=(int64_t)a*b;
    ok=cf_mul_i32(a,b,&out);
    fits=expected>=INT32_MIN && expected<=INT32_MAX;
    if(ok!=fits || (fits ? out!=(int32_t)expected : out!=123)) abort();
    (void)cf_checksum(data,size);
    return 0;
}
