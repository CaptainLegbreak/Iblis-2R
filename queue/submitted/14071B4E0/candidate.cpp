#include <xmmintrin.h>

struct alignas(16) Quad_14071CD40
{
    float a[4];
};
extern const Quad_14071CD40 g_0000000141578370;   // 0x0000000141578370

// A 4 by 4 matrix by columns.
struct Matrix_14071B4E0
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vW;                              // 0x30
};
inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline float GetY(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))); }
inline float GetZ(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))); }
inline __m128 VectorSet(float x, float y, float z, float w)
{
    __m128 v;
    v.m128_f32[0] = x;
    v.m128_f32[1] = y;
    v.m128_f32[2] = z;
    v.m128_f32[3] = w;
    return v;
}

// Moves an inertia tensor away from the centre of mass by an offset.
// 0x000000014071B4E0
Matrix_14071B4E0 sub_000000014071B4E0(const Matrix_14071B4E0* pInertia, const __m128* pOffset, float fMass)
{
    float fXX = GetX(pInertia->vX);
    float fYY = GetY(pInertia->vY);
    float fZZ = GetZ(pInertia->vZ);
    float fXY = GetY(pInertia->vX);
    float fXZ = GetZ(pInertia->vX);
    float fYZ = GetZ(pInertia->vY);
    const float x = GetX(*pOffset);
    const float y = GetY(*pOffset);
    const float z = GetZ(*pOffset);
    fXX += fMass * (y * y + z * z);
    fYY += fMass * (z * z + x * x);
    fZZ += fMass * (x * x + y * y);
    fXY -= fMass * x * y;
    fXZ -= fMass * x * z;
    fYZ -= fMass * y * z;
    Matrix_14071B4E0 t;
    t.vX = VectorSet(fXX, fXY, fXZ, 0.0f);
    t.vY = VectorSet(fXY, fYY, fYZ, 0.0f);
    t.vZ = VectorSet(fXZ, fYZ, fZZ, 0.0f);
    t.vW = *reinterpret_cast<const __m128*>(&g_0000000141578370);
    return t;
}
