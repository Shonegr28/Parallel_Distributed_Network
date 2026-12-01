// OWNER: Shone George Kutty Renjan
// NOTE: USED Chapter 3, Section 3 to implement reduction kernel 
#include <limits.h>
#include <cuda_runtime.h>

// Holds for comparison
struct Candidate {unsigned int hash;unsigned int nonce; unsigned int idx;};

//Based on the hash value, picks the better candidate
__device__ Candidate pick_better(Candidate a, Candidate b) {
    if (a.hash == UINT_MAX && b.hash == UINT_MAX)
        return { UINT_MAX, 0u, UINT_MAX }; // Both invalid, return a default candidate
    if (b.hash < a.hash) return b;
    if (a.hash < b.hash) return a;
    return (b.idx < a.idx) ? b : a; // smaller index wins tie
}

// Reduction Kernel
__global__ void reduction_kernel(const unsigned int* __restrict__ d_hash_in, const unsigned int* __restrict__ d_nonce_in, unsigned int* d_hash_partial, unsigned int* d_nonce_partial,
    unsigned int n_trials)
{
    // 
    extern __shared__ Candidate smem[];

    const unsigned int tid = threadIdx.x;
    const unsigned int i   = blockIdx.x * (blockDim.x * 2u) + tid;
    const unsigned int j   = i + blockDim.x;

    // Load candidates into shared memory
    auto load = [&](unsigned int k) -> Candidate {
        if (k >= n_trials) return { UINT_MAX, 0u, UINT_MAX };
        return { d_hash_in[k], d_nonce_in[k], k };
    };

    smem[tid] = pick_better(load(i), load(j));// Compare pairs of elements and store the better one in shared memory
    __syncthreads();

    // Tree reduction in shared memory
    for (unsigned int stride = blockDim.x / 2u; stride > 0u; stride >>= 1u) {
        if (tid < stride)
            smem[tid] = pick_better(smem[tid], smem[tid + stride]);
        __syncthreads();
    }

    // Write block result
    if (tid == 0u) {
        d_hash_partial[blockIdx.x]  = smem[0].hash;
        d_nonce_partial[blockIdx.x] = smem[0].nonce;
    }
}