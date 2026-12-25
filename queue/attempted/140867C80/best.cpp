#include <xmmintrin.h>
#include <new>

struct Vec2_140928F50
{
    float x;
    float y;
};

extern const float g_000000014157B538[2];   // 0x000000014157B538
extern const Vec2_140928F50 g_0000000141C24110[2];   // 0x0000000141C24110
extern const Vec2_140928F50 g_0000000141C24120[32];   // 0x0000000141C24120

namespace
{
// 0x0000000140928F50
__declspec(noinline) Vec2_140928F50 sub_0000000140928F50(int nKind, unsigned int nIndex)
{
    Vec2_140928F50 tResult = {};
    if (nKind == 1)
        tResult.x = g_000000014157B538[nIndex & 1];
    else if (nKind == 2)
    {
        const Vec2_140928F50& tEntry = g_0000000141C24110[nIndex & 1];
        Vec2_140928F50 tCopy = { tEntry.x, tEntry.y };
        return tCopy;
    }
    else if (nKind == 3)
    {
        const Vec2_140928F50& tEntry = g_0000000141C24120[nIndex & 0x1f];
        Vec2_140928F50 tCopy = { tEntry.x, tEntry.y };
        return tCopy;
    }
    return tResult;
}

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
    Matrix_140B51B50() {}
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

inline Vec2_140928F50 operator*(const Vec2_140928F50& a, float f) { return { a.x * f, a.y * f }; }
inline Vec2_140928F50 operator/(const Vec2_140928F50& a, const Vec2_140928F50& b) { return { a.x / b.x, a.y / b.y }; }
inline Vec2_140928F50 Mul2(const Vec2_140928F50& a, const float& f) { return { a.x * f, a.y * f }; }
inline Vec2_140928F50 Mul3(Vec2_140928F50 a, float f) { a.x *= f; a.y *= f; return a; }
inline Vec2_140928F50 Div(Vec2_140928F50 a, Vec2_140928F50 b) { return { a.x / b.x, a.y / b.y }; }
inline Vec2_140928F50 Div2(Vec2_140928F50 a, const Vec2_140928F50& b) { a.x /= b.x; a.y /= b.y; return a; }
struct Dimensions_140867C80
{
    char a00[0x10];
    Vec2_140928F50 tSize;                      // 0x10
};
struct Target_140867C80
{
    void* p00;                                 // 0x00
    Dimensions_140867C80* pDimensions;         // 0x08
};
struct Render_140867C80
{
    char a000000[0x1267E8];
    Target_140867C80* pTarget;                 // 0x1267E8
    int nFrame;                                // 0x1267F0

    Matrix_140B51B50 sub_0000000140867C80(int nKind);
};
union Vector_140867C80
{
    __m128 v;
    struct { float x, y, z, w; };
    struct { Vec2_140928F50 a, b; };

    Vector_140867C80() {}
    Vector_140867C80(__m128 t) : v(t) {}
    explicit Vector_140867C80(const Vec2_140928F50& t) : a(t) {}
    Vector_140867C80(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
};
extern const float g_0000000141735A60;   // 0x0000000141735A60
inline float Mul(float a, float b) { return a * b; }
struct Pair
{
    float x, y, z, w;

    Pair(const Vec2_140928F50& t, const Vec2_140928F50& u = Vec2_140928F50()) { *(Vec2_140928F50*)&x = t; *(Vec2_140928F50*)&z = u; }
};
struct Vec4_140867C80
{
    float x, y, z, w;
};
inline Matrix_140B51B50 Compose(const __m128& vPosition, const __m128& qRotation, const __m128& vScale) { return sub_0000000140B51B50(vPosition, qRotation, vScale); }

// The matrix that moves the picture by this frame's part of a pixel.
// 0x0000000140867C80
Matrix_140B51B50 Render_140867C80::sub_0000000140867C80(int nKind)
{
    char aBuffer[16]; aBuffer[0] = 0;
    alignas(16) const Vec2_140928F50 o = sub_0000000140928F50(nKind, (nFrame - 1) & 31); const Dimensions_140867C80& d = *pTarget->pDimensions; Vector_140867C80 t; t.a = o; t.b = {}; t.x = t.x * g_0000000141735A60 / d.tSize.x; t.y = t.y * g_0000000141735A60 / d.tSize.y; 
    return Compose(*(const __m128*)&t, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), _mm_set1_ps(1.0f));
}
