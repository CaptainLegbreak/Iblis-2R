struct Vector3_1400BD5D0
{
    float fX;
    float fY;
    float fZ;

    Vector3_1400BD5D0() {}
    Vector3_1400BD5D0(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
    Vector3_1400BD5D0 operator+(const Vector3_1400BD5D0& o) const { return Vector3_1400BD5D0(fX + o.fX, fY + o.fY, fZ + o.fZ); }
    Vector3_1400BD5D0 operator*(float f) const { return Vector3_1400BD5D0(fX * f, fY * f, fZ * f); }
};

struct Vec3_140867150
{
    float a[3];

    Vec3_140867150() {}
    Vec3_140867150(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vec3_140867150(const Vector3_1400BD5D0& o) { a[0] = o.fX; a[1] = o.fY; a[2] = o.fZ; }
};

inline Vec3_140867150 operator+(const Vec3_140867150& l, const Vec3_140867150& r) { Vec3_140867150 t; for (int i = 0; i < 3; ++i) t.a[i] = l.a[i] + r.a[i]; return t; }
inline Vec3_140867150 operator-(const Vec3_140867150& l, const Vec3_140867150& r) { Vec3_140867150 t; for (int i = 0; i < 3; ++i) t.a[i] = l.a[i] - r.a[i]; return t; }
inline Vec3_140867150 operator*(const Vec3_140867150& l, float f) { Vec3_140867150 t; for (int i = 0; i < 3; ++i) t.a[i] = l.a[i] * f; return t; }
inline float Dot(const Vec3_140867150& l, const Vec3_140867150& r) { return l.a[0] * r.a[0] + l.a[1] * r.a[1] + l.a[2] * r.a[2]; }

struct Quaternion_1400BD5D0
{
    float fX;
    float fY;
    float fZ;
    float fW;
};

inline Vector3_1400BD5D0 Cross_1400BD5D0(const Vector3_1400BD5D0& a, const Vector3_1400BD5D0& b)
{
    return Vector3_1400BD5D0(a.fY * b.fZ - a.fZ * b.fY, a.fZ * b.fX - a.fX * b.fZ, a.fX * b.fY - a.fY * b.fX);
}

namespace {
// Rotates a vector by a unit quaternion: v + 2 * (q x (q x v + w * v)).
// 0x00000001400BD5D0
__declspec(noinline) Vector3_1400BD5D0 sub_00000001400BD5D0(const Quaternion_1400BD5D0& tQuat, const Vector3_1400BD5D0& tVector)
{
    Vector3_1400BD5D0 tAxis(tQuat.fX, tQuat.fY, tQuat.fZ);
    Vector3_1400BD5D0 tCross = Cross_1400BD5D0(tAxis, tVector) + tVector * tQuat.fW;
    Vector3_1400BD5D0 tResult;
    tResult = Cross_1400BD5D0(tAxis, tCross) * 2.0f + tVector;
    return tResult;
}
}

extern const Vector3_1400BD5D0 g_000000014157A010;   // 0x000000014157A010
extern const Vec3_140867150 g_000000014157A000;   // 0x000000014157A000

struct Camera_140867150
{
    unsigned char pad0[0x100];
    Vec3_140867150 tPosition;           // 0x100
    Vec3_140867150 tOverride;           // 0x10C
    bool bOverride;                     // 0x118
    Quaternion_1400BD5D0 tRotation;     // 0x11C

    Vec3_140867150 GroundPoint() const;
};

// Where the view ray from the position meets the ground plane (y = 0), or the override point when set.
// 0x0000000140867150
Vec3_140867150 Camera_140867150::GroundPoint() const
{
    if (bOverride)
        return tOverride;
    Vec3_140867150 tOrigin = tPosition;
    Vec3_140867150 tResult = g_000000014157A000;
    Vector3_1400BD5D0 tRotated;
    tRotated = sub_00000001400BD5D0(tRotation, g_000000014157A010);
    Vec3_140867150 tDirection = tRotated;
    Vec3_140867150 tNormal(0.0f, 1.0f, 0.0f);
    Vec3_140867150 tPlane(0.0f, 0.0f, 0.0f);
    float fDenominator = Dot(tDirection, tNormal);
    if (!(fDenominator >= 0.0f))
    {
        float fT = Dot(tPlane - tOrigin, tNormal) / fDenominator;
        tResult = tDirection * fT + tOrigin;
    }
    return tResult;
}
