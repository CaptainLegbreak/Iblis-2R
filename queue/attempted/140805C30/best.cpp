// Fills nCount 12-byte (three 32-bit words) entries with one value: aligned destinations of 4 or more entries go
// through three rotated 16-byte patterns written with streaming stores, anything else is copied entry by entry.
#include <xmmintrin.h>

struct Triple_140805C30
{
    unsigned int a;
    unsigned int b;
    unsigned int c;
};

// 0x0000000140805C30
void sub_0000000140805C30(Triple_140805C30* pDest, const Triple_140805C30* pValue, unsigned int nCount)
{
    unsigned int* p = reinterpret_cast<unsigned int*>(pDest);
    unsigned int* const pEnd = p + nCount * 3;
    if (((unsigned long long)p & 3) == 0 && nCount >= 4)
    {
        unsigned int aPattern[7];
        aPattern[0] = pValue->a;
        aPattern[1] = pValue->b;
        aPattern[2] = pValue->c;
        aPattern[3] = pValue->a;
        aPattern[4] = pValue->b;
        aPattern[5] = pValue->c;
        aPattern[6] = pValue->a;
        const unsigned int* pSource = aPattern;
        while (((unsigned long long)p & 0xF) && pSource < aPattern + 3)
            *p++ = *pSource++;
        __m128 v0 = _mm_loadu_ps(reinterpret_cast<const float*>(pSource));
        __m128 v1 = _mm_shuffle_ps(v0, v0, 0x49);
        __m128 v2 = _mm_shuffle_ps(v1, v1, 0x49);
        unsigned int* const pLast = pEnd - 12;
        for (; p <= pLast; p += 12)
        {
            _mm_stream_ps(reinterpret_cast<float*>(p), v0);
            _mm_stream_ps(reinterpret_cast<float*>(p + 4), v1);
            _mm_stream_ps(reinterpret_cast<float*>(p + 8), v2);
        }
        if (p + 4 <= pEnd)
        {
            _mm_stream_ps(reinterpret_cast<float*>(p), v0);
            p += 4;
            v0 = v1;
            if (p + 4 <= pEnd)
            {
                _mm_stream_ps(reinterpret_cast<float*>(p), v1);
                v0 = v2;
                p += 4;
            }
        }
        for (; p < pEnd; ++p)
        {
            _mm_store_ss(reinterpret_cast<float*>(p), v0);
            v0 = _mm_shuffle_ps(v0, v0, 0x39);
        }
    }
    else
    {
        const Triple_140805C30 tValue = *pValue;
        for (; p < pEnd; p += 3)
        {
            p[0] = tValue.a;
            p[1] = tValue.b;
            p[2] = tValue.c;
        }
    }
}
