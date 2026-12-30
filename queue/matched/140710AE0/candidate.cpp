#include <emmintrin.h>

struct Bounds_1406F3B50
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
};
struct MeshData_140710AE0
{
    float aMin[3];                          // 0x00
    float aMax[3];                          // 0x0C
};
struct Mesh_1406F3B50
{
    __m128 vScale;                          // 0x00
    char aUnk0x10[0x10];                    // 0x10
    const MeshData_140710AE0* pData;        // 0x20
    char aUnk0x28[0x28];                    // 0x28

    Bounds_1406F3B50 sub_0000000140710AE0() const;   // 0x0000000140710AE0
};
static const __m128 g_00000001415781A0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415781A0

inline __m128 VectorSet(float x, float y, float z)
{
    __m128 v;
    v.m128_f32[0] = x;
    v.m128_f32[1] = y;
    v.m128_f32[2] = z;
    v.m128_f32[3] = 0.0f;
    return v;
}
inline __m128 VectorSet(const float* p) { return VectorSet(p[0], p[1], p[2]); }

inline __m128* Scale(__m128* p, const __m128* v) { *p = _mm_mul_ps(*p, *v); return p; }

// The bounds of a mesh at its scale.
// 0x0000000140710AE0
Bounds_1406F3B50 Mesh_1406F3B50::sub_0000000140710AE0() const
{
    Bounds_1406F3B50 t;
    if (!pData)
    {
        t.vMin = g_00000001415781A0;
        t.vMax = g_00000001415781A0;
    }
    else
    {
        t.vMin = VectorSet(pData->aMin);
        t.vMax = VectorSet(pData->aMax);
    }
    __m128* const pMin = &t.vMin;
    __m128* const pMax = &t.vMax;
    Scale(pMin, &vScale);
    Scale(pMax, &vScale);
    return t;
}
