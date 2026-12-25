#include <emmintrin.h>
// Bit 2 of the flags that belong to kind 1, 2 or 3; false for every other kind.
// 0x000000014029CAF0
bool sub_000000014029CAF0(unsigned char nKind)
{
    // non-original: the four flags are written as one vector, as the original stores them
    unsigned int a[4];
    _mm_storeu_si128((__m128i*)a, _mm_setr_epi32(0, 0, 1, 15));
    if (nKind < 1 || nKind > 3)
        return false;
    return (a[nKind] >> 2) & 1;
}
