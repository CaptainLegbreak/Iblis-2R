#include <xmmintrin.h>

extern "C" float __cdecl atan2f(float fY, float fX);
extern "C" float __cdecl roundf(float f);
extern "C" float __cdecl sinf(float f);
extern "C" float __cdecl cosf(float f);

struct Vec3_140585910 { float x, y, z; };
inline Vec3_140585910 operator*(const Vec3_140585910& v, float f) { return { v.x * f, v.y * f, v.z * f }; }

struct SinCos_140585910
{
    float fSin;
    float fCos;

    explicit SinCos_140585910(float f) : fSin(sinf(f)), fCos(cosf(f)) {}
};
struct Vec4_140585910
{
    float x, y, z, w;

    Vec4_140585910(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4_140585910(const Vec3_140585910& v, float d) { x = v.x; y = v.y; z = v.z; w = d; }

    static Vec4_140585910 FromAxisAngle(const Vec3_140585910& vAxis, float fAngle)
    {
        const SinCos_140585910 t(fAngle * 0.5f);
        return Vec4_140585910(vAxis * t.fSin, t.fCos);
    }
    operator const __m128&() const { return reinterpret_cast<const __m128&>(*this); }
};
struct Matrix_140B51B50 { __m128 r[4]; };
// The matrix of a position, a rotation and a scale.
Matrix_140B51B50 sub_0000000140B51B50(const __m128& vPosition, const __m128& qRotation, const __m128& vScale);   // 0x0000000140B51B50
inline Matrix_140B51B50 Compose(Vec4_140585910 vPosition, Vec4_140585910 qRotation, const Vec4_140585910& vScale) { return sub_0000000140B51B50(vPosition, qRotation, vScale); }

inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline float GetZ(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))); }
inline float Sqrt(float f) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(f))); }
inline float LengthXZ(__m128 v) { const float x = GetX(v); const float z = GetZ(v); return Sqrt(x * x + z * z); }
inline const float& Max(const float& a, const float& b) { return a < b ? b : a; }
inline float Snap(float f, float fStep) { return roundf(f / fStep) * fStep; }

// What of a tile's matrix is brought to the grid.
enum
{
    SNAP_POSITION = 1,
    SNAP_ANGLE = 2,
    SNAP_SIZE = 4,
};

// Lays a tile's matrix flat on the ground, keeping its place, its turn about the upright axis and its size, each snapped to the grid if asked.
// 0x000000014085BA90
Matrix_140B51B50 sub_000000014085BA90(const Matrix_140B51B50& m, unsigned int nFlags)
{
    const __m128 vPlace = m.r[3];
    float fX = vPlace.m128_f32[0];
    float fZ = vPlace.m128_f32[2];
    const __m128 vX = m.r[0];
    float fWidth = LengthXZ(vX);
    float fDepth = LengthXZ(m.r[2]);
    float fAngle = -atan2f(-vX.m128_f32[2], GetX(vX));
    if (nFlags & SNAP_SIZE)
    {
        fWidth = Max(Snap(fWidth, 10.0f), 10.0f);
        fDepth = Max(Snap(fDepth, 10.0f), 10.0f);
    }
    if (nFlags & SNAP_POSITION)
    {
        const float fHalfWidth = fWidth * 0.5f;
        fX = Snap(fX - fHalfWidth, 10.0f) + fHalfWidth;
        const float fHalfDepth = fDepth * 0.5f;
        fZ = Snap(fZ - fHalfDepth, 10.0f) + fHalfDepth;
    }
    if (nFlags & SNAP_ANGLE)
        fAngle = Snap(fAngle, 1.5707964f);
    const Vec4_140585910 p(fX, 0.0f, fZ, 0.0f);
    const Vec4_140585910 q = Vec4_140585910::FromAxisAngle({ 0.0f, 1.0f, 0.0f }, fAngle);
    const Vec4_140585910 s(fWidth, 1.0f, fDepth, 1.0f);
    return Compose(p, q, s);
}
