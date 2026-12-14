#ifndef CFAMILY_H
#define CFAMILY_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Return 1 on success, 0 on invalid output or overflow. */
int cf_add_i32(int32_t a, int32_t b, int32_t *out);
/* Failure leaves *out unchanged. */
int cf_mul_i32(int32_t a, int32_t b, int32_t *out);
uint32_t cf_checksum(const uint8_t *data, size_t length);
#ifdef __cplusplus
}
#endif
#endif
