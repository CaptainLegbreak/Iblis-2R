#include <xmmintrin.h>

struct Matrix_140D56720
{
    __m128 r[4];
};

extern const __m128 g_00000001416B5270;   // 0x00000001416B5270
extern const __m128 g_00000001416B5280;   // 0x00000001416B5280

inline float GetX_140D56720(__m128 v) { return _mm_cvtss_f32(v); }
inline float GetY_140D56720(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))); }
inline float GetZ_140D56720(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))); }

inline __m128 SetX_140D56720(__m128 v, float x)
{
    __m128 vResult = _mm_set_ss(x);
    vResult = _mm_move_ss(v, vResult);
    return vResult;
}

inline __m128 SetY_140D56720(__m128 v, float y)
{
    __m128 vResult = _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 2, 0, 1));
    __m128 vTemp = _mm_set_ss(y);
    vResult = _mm_move_ss(vResult, vTemp);
    vResult = _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(3, 2, 0, 1));
    return vResult;
}

inline __m128 SetZ_140D56720(__m128 v, float z)
{
    __m128 vResult = _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 0, 1, 2));
    __m128 vTemp = _mm_set_ss(z);
    vResult = _mm_move_ss(vResult, vTemp);
    vResult = _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(3, 0, 1, 2));
    return vResult;
}

inline __m128 Transform_140D56720(__m128 v, const Matrix_140D56720& m)
{
    __m128 vResult = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)), m.r[0]), m.r[3]);
    vResult = _mm_add_ps(vResult, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)), m.r[1]));
    vResult = _mm_add_ps(vResult, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)), m.r[2]));
    return vResult;
}

namespace
{
struct Box_140D56720
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10

    Box_140D56720() {}
    Box_140D56720(__m128 vLow, __m128 vHigh) : vMin(vLow), vMax(vHigh) {}
    void Merge(__m128 v)
    {
        vMin = _mm_min_ps(vMin, v);
        vMax = _mm_max_ps(vMax, v);
    }
    __declspec(noinline) Box_140D56720 Transformed(const Matrix_140D56720& m) const;
};
}

// Returns the bounding box of this box's eight corners after transforming them by m.
// 0x0000000140D56720
Box_140D56720 Box_140D56720::Transformed(const Matrix_140D56720& m) const
{
    __m128 aCorners[8];
    aCorners[0] = vMin;
    aCorners[1] = vMax;
    aCorners[2] = SetX_140D56720(vMin, GetX_140D56720(vMax));
    aCorners[3] = SetY_140D56720(vMin, GetY_140D56720(vMax));
    aCorners[4] = SetZ_140D56720(vMin, GetZ_140D56720(vMax));
    aCorners[5] = SetX_140D56720(vMax, GetX_140D56720(vMin));
    aCorners[6] = SetY_140D56720(vMax, GetY_140D56720(vMin));
    aCorners[7] = SetZ_140D56720(vMax, GetZ_140D56720(vMin));

    for (__m128* p = aCorners; p != aCorners + 8; ++p)
        *p = Transform_140D56720(*p, m);

    Box_140D56720 tResult;
    tResult = Box_140D56720(g_00000001416B5270, g_00000001416B5280);
    for (__m128* p = aCorners; p != aCorners + 8; ++p)
        tResult.Merge(*p);
    return tResult;
}

struct Input_14087DE20
{
    char pad00[0x40];
    Matrix_140D56720 tTransform;            // 0x40
};
struct Output_14087DE20
{
    char pad00[0x20];
    Box_140D56720 tLocal;                   // 0x20
    Box_140D56720 tWorld;                   // 0x40
};

// Sets the output's world bounds to its local bounds transformed by the input's matrix. 0x140D56720 is defined
// here with internal linkage (noinline) so the compiler knows it leaves r9 alone, as LTCG did.
// 0x000000014087DE20
void sub_000000014087DE20(void* pUnused, const Input_14087DE20* pInput, Output_14087DE20* pOutput)
{
    pOutput->tWorld = pOutput->tLocal.Transformed(pInput->tTransform);
}
