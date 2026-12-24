// 0x0000000140F00250  constructor of a combined range over up to three optional sources: keeps the three source
// pointers and, when any is set, starts from an empty range (+infinity, -infinity) and widens it to each source's
// minimum and maximum.

#include <emmintrin.h>


namespace
{
    // 0x0000000140771F30
    __declspec(noinline) float sub_0000000140771F30()
    {
        return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000)));
    }

    // 0x0000000140E57290
    __declspec(noinline) float sub_0000000140E57290()
    {
        return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0xFF800000)));
    }
}

static inline float Min_140F00250(float fLeft, float fRight)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(fLeft), _mm_set_ss(fRight)));
}

static inline float Max_140F00250(float fLeft, float fRight)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(fLeft), _mm_set_ss(fRight)));
}

struct Source_140F00250
{
    char aUnk00[0x08];
    float fMin;                         // 0x08
    float fMax;                         // 0x0C
};

struct Range_140F00250
{
    const Source_140F00250* pFirst;     // 0x00
    const Source_140F00250* pSecond;    // 0x08
    const Source_140F00250* pThird;     // 0x10
    float fMin;                         // 0x18
    float fMax;                         // 0x1C
};

// 0x0000000140F00250
Range_140F00250* sub_0000000140F00250(Range_140F00250* pThis, const Source_140F00250* pFirst, const Source_140F00250* pSecond, const Source_140F00250* pThird)
{
    pThis->pFirst = pFirst;
    pThis->pSecond = pSecond;
    pThis->pThird = pThird;
    pThis->fMin = 0.0f;
    pThis->fMax = 0.0f;
    if (pFirst || pSecond || pThird)
    {
        float fMin = sub_0000000140771F30();
        float fMax = sub_0000000140E57290();
        pThis->fMin = fMin;
        pThis->fMax = fMax;
        if (pFirst)
        {
            fMin = Min_140F00250(fMin, pFirst->fMin);
            fMax = Max_140F00250(fMax, pFirst->fMax);
            pThis->fMin = fMin;
            pThis->fMax = fMax;
        }
        if (pSecond)
        {
            fMin = Min_140F00250(fMin, pSecond->fMin);
            fMax = Max_140F00250(fMax, pSecond->fMax);
            pThis->fMin = fMin;
            pThis->fMax = fMax;
        }
        if (pThird)
        {
            fMin = Min_140F00250(fMin, pThird->fMin);
            fMax = Max_140F00250(fMax, pThird->fMax);
            pThis->fMin = fMin;
            pThis->fMax = fMax;
        }
    }
    return pThis;
}
