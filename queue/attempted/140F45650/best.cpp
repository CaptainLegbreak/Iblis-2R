#include <xmmintrin.h>

extern float g_0000000141F78F58;   // 0x0000000141F78F58

struct Stream_140F45650
{
    char* pData;                    // 0x00
    unsigned int n08;               // 0x08
    unsigned int nStride;           // 0x0C
};

struct alignas(16) Vec4_140F45650
{
    float x, y, z, w;
};

inline void Fill16_140F45650(char* p, char* pEnd, const Vec4_140F45650& tValue)
{
    if (((unsigned long long)p & 0xF) == 0)
    {
        __m128 v = _mm_load_ps(&tValue.x);
        for (; p <= pEnd - 0x40; p += 0x40)
        {
            _mm_storeu_ps(reinterpret_cast<float*>(p), v);
            _mm_storeu_ps(reinterpret_cast<float*>(p + 0x10), v);
            _mm_storeu_ps(reinterpret_cast<float*>(p + 0x20), v);
            _mm_storeu_ps(reinterpret_cast<float*>(p + 0x30), v);
        }
        for (; p < pEnd; p += 0x10)
            _mm_storeu_ps(reinterpret_cast<float*>(p), v);
    }
    else
    {
        __m128 v = _mm_load_ps(&tValue.x);
        for (; p < pEnd; p += 0x10)
            _mm_storeu_ps(reinterpret_cast<float*>(p), v);
    }
}

inline char* At_140F45650(Stream_140F45650 s, unsigned int i)
{
    return s.pData + i * s.nStride;
}

inline unsigned int Count_140F45650(Stream_140F45650 s, unsigned int nFirst, unsigned int nLast)
{
    return s.nStride ? nLast - nFirst : 1;
}

inline void FillRange_140F45650(Stream_140F45650 s, unsigned int nFirst, unsigned int nLast, const Vec4_140F45650& tValue)
{
    char* p = At_140F45650(s, nFirst);
    unsigned int n = Count_140F45650(s, nFirst, nLast);
    Fill16_140F45650(p, p + (n << 4), tValue);
}

// Fills elements nFirst to nLast of the stream (one element when the stride is 0) with (1, 0, 0, the global w).
// 0x0000000140F45650
void sub_0000000140F45650(Stream_140F45650 tStream, unsigned int nFirst, unsigned int nLast)
{
    Vec4_140F45650 tValue;
    tValue.x = 1.0f;
    tValue.y = 0.0f;
    tValue.z = 0.0f;
    tValue.w = g_0000000141F78F58;
    FillRange_140F45650(tStream, nFirst, nLast, tValue);
}
