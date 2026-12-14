#include <stdint.h>
#include <stdio.h>
/* Host simulation: wrap-safe tick arithmetic; no physical GPIO. */
typedef struct { uint32_t last; unsigned led; } controller;
static void tick(controller *c, uint32_t now) {
    if ((uint32_t)(now - c->last) >= 100u) {
        c->last = now;
        c->led ^= 1u;
    }
}
int main(void) {
    controller c = {UINT32_MAX - 49u, 0};
    tick(&c, 49u);
    if (c.led != 0) return 1;
    tick(&c, 50u);
    printf("LED=%u\n", c.led);
    return c.led == 1 ? 0 : 1;
}
