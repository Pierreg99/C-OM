__kernel void add(__global const float *a, __global const float *b,
                  __global float *out, const uint n) {
    const size_t i = get_global_id(0);
    if (i < n) out[i] = a[i] + b[i];
}
