#include <emmintrin.h>

namespace
{
// The vector helpers are DirectXMath's: XMVectorGetX to GetW, XMVectorSetW and XMVectorScale.
inline float GetX_140B51B50(__m128 v) { return _mm_cvtss_f32(v); }
inline float GetY_140B51B50(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))); }
inline float GetZ_140B51B50(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))); }
inline float GetW_140B51B50(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3))); }
inline __m128 SetW_140B51B50(__m128 v, float w) { __m128 r = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3)); __m128 t = _mm_set_ss(w); r = _mm_move_ss(r, t); return _mm_shuffle_ps(r, r, _MM_SHUFFLE(0, 2, 1, 3)); }
inline __m128 Scale_140B51B50(__m128 v, float f) { __m128 r = _mm_set_ps1(f); return _mm_mul_ps(r, v); }

union Vec4_140B51B50
{
    __m128 v;
    struct { float x, y, z, w; };

    Vec4_140B51B50() {}
    Vec4_140B51B50(__m128 t) : v(t) {}
    Vec4_140B51B50(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
};
struct Matrix_140B51B50
{
    __m128 r[4];
};

struct Scalar_140B51B50 { float f; };

// Makes the matrix of a position, a rotation and a scale.
// 0x0000000140B51B50
__declspec(noinline) Matrix_140B51B50 sub_0000000140B51B50(const __m128& vPosition, const __m128& qRotation, const __m128& vScale)
{
    const float x = GetX_140B51B50(qRotation);
    Scalar_140B51B50 tY;
    tY.f = GetY_140B51B50(qRotation);
    const float y = tY.f;   // non-original: through a struct, which gives the original's order of loads
    const float z = GetZ_140B51B50(qRotation);
    const float w = GetW_140B51B50(qRotation);
    Matrix_140B51B50 m;
    m.r[0] = Scale_140B51B50(Vec4_140B51B50(1.0f - (y + y) * y - (z + z) * z, (x + x) * y + (w + w) * z, (x + x) * z - (w + w) * y, 0.0f).v, GetX_140B51B50(vScale));
    m.r[1] = Scale_140B51B50(Vec4_140B51B50((x + x) * y - (w + w) * z, 1.0f - (x + x) * x - (z + z) * z, (y + y) * z + (w + w) * x, 0.0f).v, GetY_140B51B50(vScale));
    m.r[2] = Scale_140B51B50(Vec4_140B51B50((x + x) * z + (w + w) * y, (y + y) * z - (w + w) * x, 1.0f - (x + x) * x - (y + y) * y, 0.0f).v, GetZ_140B51B50(vScale));
    m.r[3] = SetW_140B51B50(vPosition, 1.0f);
    return m;
}
}

struct Tile_14085B9B0
{
    int nX;                                    // 0x00
    int nY;                                    // 0x04
};
struct Vec3_14085B9B0
{
    float x, y, z;
};
inline Vec3_14085B9B0 MakeVec3(float a, float b, float c) { return { a, b, c }; }
// DirectXMath's XMLoadFloat3.
inline __m128 Load_14085B9B0(const Vec3_14085B9B0& v)
{
    const __m128 xy = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(&v)));
    const __m128 z = _mm_load_ss(&v.z);
    return _mm_movelh_ps(xy, z);
}
inline Matrix_140B51B50 Compose(__m128 vPosition, const __m128& qRotation, const __m128& vScale) { return sub_0000000140B51B50(vPosition, qRotation, vScale); }

// The matrix that puts a 10 by 10 square on a tile, drawn towards the viewer by a height.
// 0x000000014085B9B0
Matrix_140B51B50 sub_000000014085B9B0(const Tile_14085B9B0& tTile, float fHeight)
{
const float f = fHeight * -2.0f;
    const Vec3_14085B9B0 d = MakeVec3(-0.61237246f, -0.5f, -0.61237246f);
    const Vec3_14085B9B0 v = MakeVec3(tTile.nX * 10.0f + 5.0f + f * d.x, 0.0f + f * d.y, tTile.nY * 10.0f + 5.0f + f * d.z);
    return Compose(Load_14085B9B0(v), _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), _mm_setr_ps(10.0f, 1.0f, 10.0f, 0.0f));
}
