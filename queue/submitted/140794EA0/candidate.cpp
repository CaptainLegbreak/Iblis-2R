#include <intrin.h>
#include <string.h>
void sub_00000001407944C0(void* pTo, unsigned int nValue, unsigned int nCount);   // 0x00000001407944C0
void sub_00000001407946E0(void* pTo, const void* pValue, unsigned int nCount);   // 0x00000001407946E0
void sub_0000000140794920(void* pTo, unsigned long long nValue, unsigned int nCount);   // 0x0000000140794920
void sub_0000000140794B10(void* pTo, const void* pValue, unsigned int nCount);   // 0x0000000140794B10
void sub_0000000140794C70(void* pTo, __m128 tValue, unsigned int nCount);   // 0x0000000140794C70

__forceinline bool Even(const void* p) { return !(reinterpret_cast<unsigned long long>(p) & 1); }
// Fills memory with a value of two bytes, past the cache for the most part.
__forceinline void Fill16_140794EA0(void* pAt, unsigned short nValue, unsigned int nCount)
{
    char* p = static_cast<char*>(pAt);
    char* pLast = p + static_cast<unsigned long long>(nCount) * 2;
    char* const pEnd = pLast;
    const unsigned int nTwo = (static_cast<unsigned int>(nValue) << 16) | nValue;
    if (Even(p) & (nCount >= 16))
    {
        const __m128 tAll = _mm_castsi128_ps(_mm_set1_epi32(nTwo));
        const unsigned long long nOdd = reinterpret_cast<unsigned long long>(p) & 3;
        if (nOdd)
            *reinterpret_cast<unsigned short*>(p) = nValue;
        p = nOdd ? p + 2 : p;
        pLast -= 4;
        while ((reinterpret_cast<unsigned long long>(p) & 15) && p <= pLast)
        {
            *reinterpret_cast<unsigned int*>(p) = nTwo;
            p += 4;
        }
        pLast -= 28;
        while (p <= pLast)
        {
            _mm_stream_ps(reinterpret_cast<float*>(p), tAll);
            _mm_stream_ps(reinterpret_cast<float*>(p + 16), tAll);
            p += 32;
        }
    }
    if (p < pEnd)
    {
        do
        {
            *reinterpret_cast<unsigned short*>(p) = nValue;
            p += 2;
        }
        while (p < pEnd);
    }}
// Fills memory with nCount copies of a value of nSize bytes.
// 0x0000000140794EA0
void sub_0000000140794EA0(void* pTo, const void* pValue, unsigned int nCount, unsigned int nSize)
{
    switch (nSize)
    {
    case 1:
        memset(pTo, *static_cast<const unsigned char*>(pValue), nCount);
        break;
    case 2:
        Fill16_140794EA0(pTo, *static_cast<const unsigned short*>(pValue), nCount);
        break;
    case 4:
        sub_00000001407944C0(pTo, *static_cast<const unsigned int*>(pValue), nCount);
        break;
    case 6:
        sub_00000001407946E0(pTo, pValue, nCount);
        break;
    case 8:
        sub_0000000140794920(pTo, *static_cast<const unsigned long long*>(pValue), nCount);
        break;
    case 12:
        sub_0000000140794B10(pTo, pValue, nCount);
        break;
    case 16:
        sub_0000000140794C70(pTo, _mm_loadu_ps(static_cast<const float*>(pValue)), nCount);
        break;
    }
}
