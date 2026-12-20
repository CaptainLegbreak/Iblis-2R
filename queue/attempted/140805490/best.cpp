#include <intrin.h>
#include <emmintrin.h>

// Fills nCount 16-bit values with nValue: 32-byte SSE stores once the destination is aligned, rep stosw for the rest.
// 0x0000000140805490
void sub_0000000140805490(unsigned short* pDest, unsigned short nValue, unsigned int nCount)
{
    unsigned int nPair = (unsigned int)nValue << 16 | nValue;
    unsigned char* p = reinterpret_cast<unsigned char*>(pDest);
    unsigned char* pEnd = p + (unsigned long long)nCount * 2;
    unsigned char bLong = nCount >= 16;
    unsigned char* pStop = pEnd;
    if ((unsigned char)(bLong & (unsigned char)~(unsigned char)(unsigned long long)p))
    {
        __m128i vFill = _mm_set1_epi32((int)nPair);
        if ((unsigned long long)p & 3)
        {
            *reinterpret_cast<unsigned short*>(p) = nValue;
            p += 2;
        }
        pEnd -= 4;
        while ((unsigned long long)p & 15)
        {
            if (p > pEnd)
                break;
            *reinterpret_cast<unsigned int*>(p) = nPair;
            p += 4;
        }
        pEnd -= 0x1c;
        while (p <= pEnd)
        {
            _mm_storeu_ps(reinterpret_cast<float*>(p), _mm_castsi128_ps(vFill));
            _mm_storeu_ps(reinterpret_cast<float*>(p + 16), _mm_castsi128_ps(vFill));
            p += 32;
        }
    }
    if (p < pStop)
        __stosw(reinterpret_cast<unsigned short*>(p), nValue, ((unsigned long long)(pStop - p) - 1) / 2 + 1);
}
