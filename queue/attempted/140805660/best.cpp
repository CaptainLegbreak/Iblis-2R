#include <xmmintrin.h>

static inline void FillSse(unsigned short* dst, unsigned short* end, const unsigned short* src)
{
    unsigned short a = src[0];
    unsigned short b = src[1];
    unsigned short c = src[2];
    unsigned int pat[8];
    pat[0] = ((unsigned int)b << 16) | a;
    pat[1] = ((unsigned int)a << 16) | c;
    pat[2] = ((unsigned int)c << 16) | b;
    pat[3] = pat[0];
    pat[4] = pat[1];
    pat[5] = pat[2];
    pat[6] = pat[0];
    pat[7] = pat[1];
    const unsigned short* q = (const unsigned short*)pat;
    while (((size_t)dst & 15) != 0 && q < (const unsigned short*)(pat + 4))
        *dst++ = *q++;
    __m128 v0 = _mm_loadu_ps((const float*)q);
    __m128 v1 = _mm_shuffle_ps(v0, v0, 0x49);
    while (dst <= end - 24) {
        _mm_storeu_ps((float*)dst, v0);
        _mm_storeu_ps((float*)(dst + 8), v1);
        _mm_storeu_ps((float*)(dst + 16), v1);
        dst += 24;
    }
    if (dst + 8 <= end) {
        _mm_storeu_ps((float*)dst, v0);
        dst += 8;
        v0 = v1;
        if (dst + 8 <= end) {
            _mm_storeu_ps((float*)dst, v1);
            dst += 8;
        }
    }
    while (dst <= end - 2) {
        _mm_store_ss((float*)dst, v0);
        dst += 2;
        v0 = _mm_shuffle_ps(v0, v0, 0x39);
    }
    if (dst < end)
        *dst = c;
}

// 0x140805660
void sub_0000000140805660(unsigned short* dst, const unsigned short* src, unsigned int count)
{
    unsigned short* end = dst + count * 3;
    size_t mis = (size_t)dst & 15;
    if ((mis == 0) & (count >= 8)) {
        FillSse(dst, end, src);
    } else {
        if (dst < end) {
            unsigned short a = src[0];
            unsigned short b = src[1];
            unsigned short c = src[2];
            do {
                dst[0] = a;
                dst[1] = b;
                dst[2] = c;
                dst += 3;
            } while (dst < end);
        }
    }
}
