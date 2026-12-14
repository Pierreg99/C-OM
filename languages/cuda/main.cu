#include <cuda_runtime.h>
#include <cstdio>
__global__ void add(int *out) { *out = 20 + 22; }
int main() {
    int *out = nullptr;
    if (cudaMallocManaged(&out, sizeof(int)) != cudaSuccess) return 1;
    add<<<1, 1>>>(out);
    auto status = cudaDeviceSynchronize();
    int result = status == cudaSuccess && *out == 42 ? 0 : 1;
    if (status == cudaSuccess) std::printf("%d\n", *out);
    cudaFree(out);
    return result;
}
