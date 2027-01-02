#ifndef QUANT_H
#define QUANT_H

#include <stdint.h>

static inline int8_t requantize_i32_to_i8(int32_t accumulator, int32_t mult, int shift)
{
    int64_t product = (int64_t)accumulator * (int64_t)mult;
    int64_t shifted = (shift > 0) ? ((product + (1LL << (shift - 1))) >> shift) : product;

    if (shifted > 127) {
        return 127;
    } else if (shifted < -128) {
        return -128;
    } else {
        return (int8_t)shifted;
    }
}

static inline void requantize_matrix(const int32_t *in, int8_t *out, int count, int32_t mult, int shift)
{
    for (int i = 0; i < count; ++i) {
        out[i] = requantize_i32_to_i8(in[i], mult, shift);
    }
}

#endif