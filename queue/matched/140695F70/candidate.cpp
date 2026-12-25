#include <intrin.h>

extern const __m128 g_00000001415CD2E0;   // 0x00000001415CD2E0
extern const __m128 g_00000001415CD2F0;   // 0x00000001415CD2F0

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

inline float GetX_140CD24C0(__m128 v) { return _mm_cvtss_f32(v); }
inline float GetY_140CD24C0(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))); }
inline float GetZ_140CD24C0(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))); }

inline __m128 SetX_140CD24C0(__m128 v, float x)
{
    __m128 vResult = _mm_set_ss(x);
    vResult = _mm_move_ss(v, vResult);
    return vResult;
}

inline __m128 SetY_140CD24C0(__m128 v, float y)
{
    __m128 vResult = _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 2, 0, 1));
    __m128 vTemp = _mm_set_ss(y);
    vResult = _mm_move_ss(vResult, vTemp);
    vResult = _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(3, 2, 0, 1));
    return vResult;
}

inline __m128 SetZ_140CD24C0(__m128 v, float z)
{
    __m128 vResult = _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 0, 1, 2));
    __m128 vTemp = _mm_set_ss(z);
    vResult = _mm_move_ss(vResult, vTemp);
    vResult = _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(3, 0, 1, 2));
    return vResult;
}

inline __m128 Transform_140CD24C0(__m128 v, const Matrix_140B51B50& m)
{
    __m128 vResult = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)), m.r[0]), m.r[3]);
    vResult = _mm_add_ps(vResult, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)), m.r[1]));
    vResult = _mm_add_ps(vResult, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)), m.r[2]));
    return vResult;
}

struct Box_140CD24C0
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10

    Box_140CD24C0() {}
    Box_140CD24C0(__m128 vLow, __m128 vHigh) : vMin(vLow), vMax(vHigh) {}
    void Merge(__m128 v)
    {
        vMin = _mm_min_ps(vMin, v);
        vMax = _mm_max_ps(vMax, v);
    }
    Box_140CD24C0 Transformed(const Matrix_140B51B50& m) const;
};

// Returns the bounding box of this box's eight corners after transforming them by m.
// 0x0000000140CD24C0
__declspec(noinline) Box_140CD24C0 Box_140CD24C0::Transformed(const Matrix_140B51B50& m) const
{
    __m128 aCorners[8];
    aCorners[0] = vMin;
    aCorners[1] = vMax;
    aCorners[2] = SetX_140CD24C0(vMin, GetX_140CD24C0(vMax));
    aCorners[3] = SetY_140CD24C0(vMin, GetY_140CD24C0(vMax));
    aCorners[4] = SetZ_140CD24C0(vMin, GetZ_140CD24C0(vMax));
    aCorners[5] = SetX_140CD24C0(vMax, GetX_140CD24C0(vMin));
    aCorners[6] = SetY_140CD24C0(vMax, GetY_140CD24C0(vMin));
    aCorners[7] = SetZ_140CD24C0(vMax, GetZ_140CD24C0(vMin));

    for (__m128* p = aCorners; p != aCorners + 8; ++p)
        *p = Transform_140CD24C0(*p, m);

    Box_140CD24C0 tResult;
    tResult = Box_140CD24C0(g_00000001415CD2E0, g_00000001415CD2F0);
    for (__m128* p = aCorners; p != aCorners + 8; ++p)
        tResult.Merge(*p);
    return tResult;
}

}

struct Quat_140695F70
{
    float x, y, z, w;
    Quat_140695F70(const Quat_140695F70& t) : x(t.x), y(t.y), z(t.z), w(t.w) {}
};

struct Vec3_140695F70
{
    float x, y, z;

    Vec3_140695F70() {}
    Vec3_140695F70(float a, float b, float c) : x(a), y(b), z(c) {}
    Vec3_140695F70(const Vec3_140695F70& t) : x(t.x), y(t.y), z(t.z) {} 
};
union Vector_140695F70
{
    __m128 v;
    struct { float x, y, z, w; };

    Vector_140695F70(__m128 t) : v(t) {}
    operator __m128() const { return v; }
    Vector_140695F70(const Vec3_140695F70& t, float d) { x = t.x; y = t.y; z = t.z; w = d; }
    Vector_140695F70(const Quat_140695F70& t) { x = t.x; y = t.y; z = t.z; w = t.w; }
    Vector_140695F70(const Vector_140695F70& t) { v = t.v; }
};
struct Vec4_140695F70
{
    float x, y, z, w;

    Vec4_140695F70(const Vec3_140695F70& t, float d) { x = t.x; y = t.y; z = t.z; w = d; }
    operator __m128() const { return _mm_loadu_ps(&x); }
};
inline Matrix_140B51B50 Compose(const Vector_140695F70& vPosition, Vector_140695F70 qRotation, const Vec4_140695F70& vScale) { return sub_0000000140B51B50(*(const __m128*)&vPosition, *(const __m128*)&qRotation, *(const __m128*)&vScale); }

inline Matrix_140B51B50 MakeMatrix(const Vec3_140695F70& p, Vector_140695F70 q, const Vec3_140695F70& c) { return Compose(Vector_140695F70(p, 0.0f), Vector_140695F70(q).v, Vec4_140695F70(c, 1.0f)); }
// A thing's place in the world.
struct First_140694D70
{
    Vec3_140695F70 vPosition;                  // 0x00
    Vec3_140695F70 vScale;                     // 0x0C
    Quat_140695F70 qRotation;                  // 0x18
    char a28[0x4];

    Vec3_140695F70 GetPosition() const { return vPosition; }
    Vec3_140695F70 GetScale() const { return vScale; }
    Vector_140695F70 GetRotationVector() const { return Vector_140695F70(qRotation); }
    Matrix_140B51B50 GetMatrix() const { return MakeMatrix(GetPosition(), GetRotationVector(), GetScale()); }
};
struct Second_140694D70
{
    char a00[0x20];
    Box_140CD24C0 tLocal;                      // 0x20
    Box_140CD24C0 tWorld;                      // 0x40
};
struct World_140695F70
{
    char a0000[0x1150];
    Box_140CD24C0 tBounds;                     // 0x1150
};
struct Visit_140694D70
{
    World_140695F70* pWorld;                   // 0x00
};
struct Pack_140694D70
{
    Second_140694D70* pSecond;                 // 0x00
    First_140694D70* pFirst;                   // 0x08
};

// Works out the box of a thing in the world and makes the world's box hold it (std::apply for the visitor of 0x140694D70).
// 0x0000000140695F70
void sub_0000000140695F70(Visit_140694D70& tVisit, Pack_140694D70 tPack)
{
    First_140694D70& tFirst = *tPack.pFirst;
    Second_140694D70& tSecond = *tPack.pSecond;
    tSecond.tWorld = tSecond.tLocal.Transformed(tFirst.GetMatrix());
    Box_140CD24C0& tBounds = tVisit.pWorld->tBounds;
    tBounds.vMin = _mm_min_ps(tBounds.vMin, tSecond.tWorld.vMin);
    tBounds.vMax = _mm_max_ps(tBounds.vMax, tSecond.tWorld.vMax);
}
