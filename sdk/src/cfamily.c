#include "cfamily.h"
int cf_add_i32(int32_t a, int32_t b, int32_t *out) {
    if (!out || (b > 0 && a > INT32_MAX - b) ||
        (b < 0 && a < INT32_MIN - b)) return 0;
    *out = a + b;
    return 1;
}
uint32_t cf_checksum(const uint8_t *data, size_t length) {
    uint32_t hash = UINT32_C(2166136261);
    if (!data && length) return 0;
    for (size_t i = 0; i < length; ++i) {
        hash ^= data[i];
        hash *= UINT32_C(16777619);
    }
    return hash;
}
