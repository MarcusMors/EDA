#define Tw 16

__global__ void Mult(float*A, float*B, float*C, int N) {
    __shared__ float sh_A[Tw][Tw];
    __shared__ float sh_B[Tw][Tw];

    int tx = threadIdx.x;
    int ty = threadIdx.y;
    int gy = blockIdx.y * blockDim.y + ty;
    int gx = blockIdx.x * blockDim.x + tx;

    float val = 0.0f;

    for (int ph = 0; ph < N / Tw; ph++) {
        sh_A[ty][tx] = A[gy *N + ph * Tw + tx];
        sh_B[ty][tx] = B[(ph * Tw + ty)*N + gx];

        __syncthreads();
        for (int k = 0; k < Tw; ++k) {
            val += sh_A[ty][k] * sh_B[k][tx];
        }
        __syncthreads();
    }

    C[gy][gx] = val;
}




