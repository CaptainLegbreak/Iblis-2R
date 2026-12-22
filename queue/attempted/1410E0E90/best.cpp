#include <intrin.h>

struct Vector3
{
    float v[3];                             // 0x00

    Vector3() {}
    Vector3(const Vector3& t) { v[0] = t.v[0]; v[1] = t.v[1]; v[2] = t.v[2]; }
};

inline float MinFloat(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
inline float MaxFloat(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

// The two bodies stand in the unit because retail's link-time code generation knew which registers they leave alone.
// 0x0000000140943F50
static __declspec(noinline) Vector3 sub_0000000140943F50(const Vector3& a, const Vector3& b)
{
    Vector3 tResult;
    tResult.v[0] = MinFloat(a.v[0], b.v[0]);
    tResult.v[1] = MinFloat(a.v[1], b.v[1]);
    tResult.v[2] = MinFloat(a.v[2], b.v[2]);
    return tResult;
}
// 0x0000000140943F90
static __declspec(noinline) Vector3 sub_0000000140943F90(const Vector3& a, const Vector3& b)
{
    Vector3 tResult;
    tResult.v[0] = MaxFloat(a.v[0], b.v[0]);
    tResult.v[1] = MaxFloat(a.v[1], b.v[1]);
    tResult.v[2] = MaxFloat(a.v[2], b.v[2]);
    return tResult;
}

// The bounds of a list of points: four points at a time, then the rest one by one.
// 0x00000001410E0E90
void sub_00000001410E0E90(const Vector3* pPoints, unsigned int nPoints, Vector3* pMin, Vector3* pMax)
{
    unsigned int nBlocks = nPoints >> 2;
    unsigned int nLeft = nPoints;
    if (nBlocks)
    {
        const float* p = pPoints->v;
        pPoints += 4;
        __m128 vMin0 = _mm_loadu_ps(p);
        __m128 vMin1 = _mm_loadu_ps(p + 4);
        __m128 vMin2 = _mm_loadu_ps(p + 8);
        __m128 vMax0 = vMin0;
        __m128 vMax1 = vMin1;
        __m128 vMax2 = vMin2;
        while (--nBlocks)
        {
            const float* const q = pPoints->v;
            vMin0 = _mm_min_ps(vMin0, _mm_load_ps(q));
            vMin1 = _mm_min_ps(vMin1, _mm_load_ps(q + 4));
            vMin2 = _mm_min_ps(vMin2, _mm_load_ps(q + 8));
            vMax0 = _mm_max_ps(vMax0, _mm_load_ps(q));
            vMax1 = _mm_max_ps(vMax1, _mm_load_ps(q + 4));
            vMax2 = _mm_max_ps(vMax2, _mm_load_ps(q + 8));
            pPoints += 4;
        }
        __m128 v = _mm_shuffle_ps(vMin0, vMin1, 0x4E);
        v = _mm_shuffle_ps(v, v, 0x39);
        vMin1 = _mm_shuffle_ps(vMin1, vMin2, 0x4E);
        vMin2 = _mm_shuffle_ps(vMin2, vMin2, 0x39);
        __m128 vMin = _mm_min_ps(_mm_min_ps(_mm_min_ps(vMin0, v), vMin1), vMin2);
        v = _mm_shuffle_ps(vMax0, vMax1, 0x4E);
        v = _mm_shuffle_ps(v, v, 0x39);
        vMax1 = _mm_shuffle_ps(vMax1, vMax2, 0x4E);
        vMax2 = _mm_shuffle_ps(vMax2, vMax2, 0x39);
        __m128 vMax = _mm_max_ps(_mm_max_ps(_mm_max_ps(vMax0, v), vMax1), vMax2);
        for (nLeft &= 3; nLeft; --nLeft)
        {
            const __m128 vPoint = _mm_shuffle_ps(_mm_shuffle_ps(_mm_load_ss(&pPoints->v[0]), _mm_load_ss(&pPoints->v[1]), 0), _mm_load_ss(&pPoints->v[2]), 8);
            ++pPoints;
            vMin = _mm_min_ps(vMin, vPoint);
            vMax = _mm_max_ps(vMax, vPoint);
        }
        _mm_storeu_ps(pMin->v, vMin);
        _mm_storeu_ps(pMax->v, vMax);
    }
    else
    {
        const Vector3 tFirst = *pPoints++;
        *pMin = tFirst;
        *pMax = tFirst;
        for (; nLeft; --nLeft)
        {
            *pMin = sub_0000000140943F50(*pMin, *pPoints);
            *pMax = sub_0000000140943F90(*pMax, *pPoints);
            ++pPoints;
        }
    }
}
