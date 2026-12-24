// Returns whether every 4-float entry of an array equals a 3-float stream entry with a 1-float stream entry as w.
// A stream with no stride repeats its first value. Four entries are compared at a time, the rest one by one.
#include <xmmintrin.h>

struct Vec3_140F963F0
{
    float x, y, z;
    Vec3_140F963F0();   // 0x00000001402DCFB0
};

struct Stream_140F963F0
{
    const float* pData;                     // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Vec4_140F963F0
{
    float x, y, z, w;
};

extern const __m128 g_00000001415E6C20;   // 0x00000001415E6C20

// 0x0000000140F963F0
bool sub_0000000140F963F0(const Stream_140F963F0* pPositions, const Stream_140F963F0* pWeights, const Vec4_140F963F0* pValues)
{
    const Vec4_140F963F0* pEnd = pValues + pPositions->nCount;
    const float* pPosition = pPositions->pData;
    const float* pWeight = pWeights->pData;
    __declspec(align(16)) Vec3_140F963F0 aPosition[4];
    unsigned int nPositionStride = pPositions->nStride;
    if (!nPositionStride)
    {
        __m128 v = _mm_loadu_ps(pPosition);
        pPosition = &aPosition[0].x;
        _mm_store_ps(&aPosition[0].x, _mm_shuffle_ps(v, v, 0x24));
        _mm_store_ps(&aPosition[1].y, _mm_shuffle_ps(v, v, 0x49));
        _mm_store_ps(&aPosition[2].z, _mm_shuffle_ps(v, v, 0x92));
    }
    __m128 tWeight;
    unsigned int nWeightStride = pWeights->nStride;
    if (!nWeightStride)
    {
        tWeight = _mm_load_ss(pWeight);
        tWeight = _mm_shuffle_ps(tWeight, tWeight, 0);
        pWeight = (const float*)&tWeight;
    }

    const Vec4_140F963F0* pLast = pEnd - 4;
    for (; pValues <= pLast; pValues += 4)
    {
        __m128 a0 = _mm_loadu_ps(pPosition);
        __m128 a1 = _mm_loadu_ps(pPosition + 4);
        __m128 a2 = _mm_loadu_ps(pPosition + 8);
        __m128 b = _mm_load_ps(pWeight);
        __m128 t2 = _mm_shuffle_ps(a2, b, 0xEC);
        __m128 t0 = _mm_shuffle_ps(a0, b, 0x4E);
        __m128 v0 = _mm_shuffle_ps(a0, t0, 0x84);
        __m128 v1 = _mm_shuffle_ps(a1, t0, 0x74);
        v1 = _mm_shuffle_ps(v1, v1, 0x93);
        __m128 v2 = _mm_shuffle_ps(a1, t2, 0x8E);
        __m128 v3 = _mm_shuffle_ps(a2, t2, 0xD9);
        pPosition = (const float*)((const char*)pPosition + nPositionStride * 4);
        pWeight = (const float*)((const char*)pWeight + nWeightStride * 4);
        __m128 tEqual = _mm_and_ps(_mm_and_ps(_mm_cmpeq_ps(v0, _mm_load_ps(&pValues[0].x)), _mm_cmpeq_ps(v1, _mm_load_ps(&pValues[1].x))),
                                   _mm_and_ps(_mm_cmpeq_ps(v2, _mm_load_ps(&pValues[2].x)), _mm_cmpeq_ps(v3, _mm_load_ps(&pValues[3].x))));
        if (_mm_movemask_ps(_mm_cmpeq_ps(tEqual, _mm_setzero_ps())))
            return false;
    }

    for (; pValues < pEnd; ++pValues)
    {
        __m128 z = _mm_and_ps(_mm_load_ss(pPosition + 2), g_00000001415E6C20);
        __m128 xy = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pPosition);
        __m128 w = _mm_load_ss(pWeight);
        pPosition = (const float*)((const char*)pPosition + nPositionStride);
        pWeight = (const float*)((const char*)pWeight + nWeightStride);
        __m128 xyz = _mm_movelh_ps(xy, z);
        w = _mm_shuffle_ps(w, xyz, 0xE4);
        __m128 v = _mm_shuffle_ps(xyz, w, 0x24);
        if (_mm_movemask_ps(_mm_cmpneq_ps(v, _mm_load_ps(&pValues->x))))
            return false;
    }
    return true;
}
