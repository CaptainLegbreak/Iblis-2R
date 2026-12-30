// iblis: std:c++17
// Turns a 16-bit float into a 32-bit one.
#include <intrin.h>
#include <emmintrin.h>

static __forceinline unsigned int LeadingZeros(const unsigned int n)
{
    unsigned long nBit;
    if (!_BitScanReverse(&nBit, n))
        return 32;
    return 31 - nBit;
}
static __forceinline float AsFloat(const unsigned int n) { return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128((int)n))); }

// 0x00000001407942F0
float sub_00000001407942F0(const unsigned short nHalf)
{
    const unsigned int n = nHalf;
    if (n & 0x7C00)
    {
        int nBits = n & 0x7FFF;
        nBits += 0x1C000;
        nBits <<= 13;
        return AsFloat(nBits | ((n << 16) & 0x80000000));
    }
    if (unsigned int nMantissa = n & 0x3FF)
    {
        const unsigned int nSign = (n & 0xFFFF8000) << 16;
        nMantissa <<= 13;
        const unsigned int nShift = LeadingZeros(nMantissa) - 8;
        nMantissa <<= nShift;
        nMantissa += (0x70 - nShift) << 23;
        return AsFloat(nMantissa | nSign);
    }
    return AsFloat(n << 16);
}
