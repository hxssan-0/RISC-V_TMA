#ifndef MATMUL_H
#define MATMUL_H

#include <stdint.h>

#define TMA_TILE 8

// naive row-major INT8 x INT8 -> INT32 matrix multiplication
// A: M x K, B: K x N, C: M x N
static inline void matmul_scalar_naive(const int8_t *A, const int8_t *B, int32_t *C, int M, int K, int N)
{
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            int32_t sum = 0;
            for (int k = 0; k < K; ++k) {
                sum += (int32_t)A[i * K + k] * (int32_t)B[k * N + j];
            }
            C[i * N + j] = sum;
        }
    }
}

static inline void matmul_scalar_tiled(const int8_t *A, const int8_t *B, int32_t *C, int M, int K, int N)
{
    for (int i0 = 0; i0 < M; i0 += TMA_TILE) {
        int i_end = (i0 + TMA_TILE < M) ? (i0 + TMA_TILE) : M;

        for (int j0 = 0; j0 < N; j0 += TMA_TILE) {
            int j_end = (j0 + TMA_TILE < N) ? (j0 + TMA_TILE) : N;

            for (int i = i0; i < i_end; ++i) {
                for (int j = j0; j < j_end; ++j) {
                    C[i * N + j] = 0;
                }
            }

            for (int k0 = 0; k0 < K; k0 += TMA_TILE) {
                int k_end = (k0 + TMA_TILE < K) ? (k0 + TMA_TILE) : K;

                for (int i = i0; i < i_end; ++i) {
                    for (int k = k0; k < k_end; ++k) {
                        int32_t a_val = (int32_t)A[i * K + k];
                        for (int j = j0; j < j_end; ++j) {
                            C[i * N + j] += a_val * (int32_t)B[k * N + j];
                        }
                    }
                }
            }
        }
    }
}

#endif