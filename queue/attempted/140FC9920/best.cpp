#include <xmmintrin.h>

extern float g_0000000142068548;   // 0x0000000142068548

struct Stream_140FC9920
{
    char* pData;                    // 0x00
    unsigned int n08;               // 0x08
    unsigned int nStride;           // 0x0C
};

struct alignas(16) Vec4_140FC9920
{
    float x, y, z, w;
};

inline void Fill16_140FC9920(char* p, char* pEnd, const Vec4_140FC9920& tValue)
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

inline char* At_140FC9920(Stream_140FC9920 s, unsigned int i)
{
    return s.pData + i * s.nStride;
}

inline unsigned int Count_140FC9920(Stream_140FC9920 s, unsigned int nFirst, unsigned int nLast)
{
    return s.nStride ? nLast - nFirst : 1;
}

inline void FillRange_140FC9920(Stream_140FC9920 s, unsigned int nFirst, unsigned int nLast, const Vec4_140FC9920& tValue)
{
    char* p = At_140FC9920(s, nFirst);
    unsigned int n = Count_140FC9920(s, nFirst, nLast);
    Fill16_140FC9920(p, p + (n << 4), tValue);
}

// Fills elements nFirst to nLast of the stream (one element when the stride is 0) with (1, 0, 0, the global w).
// 0x0000000140FC9920
void sub_0000000140FC9920(Stream_140FC9920 tStream, unsigned int nFirst, unsigned int nLast)
{
    Vec4_140FC9920 tValue;
    tValue.x = 1.0f;
    tValue.y = 0.0f;
    tValue.z = 0.0f;
    tValue.w = g_0000000142068548;
    FillRange_140FC9920(tStream, nFirst, nLast, tValue);
}
