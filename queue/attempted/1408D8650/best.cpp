struct Vector3_1400D4D60
{
    float fX;
    float fY;
    float fZ;

    Vector3_1400D4D60() {}
    Vector3_1400D4D60(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
    Vector3_1400D4D60 operator+(const Vector3_1400D4D60& o) const { return Vector3_1400D4D60(fX + o.fX, fY + o.fY, fZ + o.fZ); }
    Vector3_1400D4D60 operator-(const Vector3_1400D4D60& o) const { return Vector3_1400D4D60(fX - o.fX, fY - o.fY, fZ - o.fZ); }
    Vector3_1400D4D60 operator*(float f) const { return Vector3_1400D4D60(fX * f, fY * f, fZ * f); }
    float Dot(const Vector3_1400D4D60& o) const { return fX * o.fX + fY * o.fY + fZ * o.fZ; }
};

struct Vec3_1408D8650
{
    float a[3];

    Vec3_1408D8650() {}
    Vec3_1408D8650(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vec3_1408D8650(const Vector3_1400D4D60& o) { a[0] = o.fX; a[1] = o.fY; a[2] = o.fZ; }
};

inline Vec3_1408D8650 operator+(const Vec3_1408D8650& l, const Vec3_1408D8650& r) { Vec3_1408D8650 t; for (int i = 0; i < 3; ++i) t.a[i] = l.a[i] + r.a[i]; return t; }
inline Vec3_1408D8650 operator-(const Vec3_1408D8650& l, const Vec3_1408D8650& r) { Vec3_1408D8650 t; for (int i = 0; i < 3; ++i) t.a[i] = l.a[i] - r.a[i]; return t; }
inline Vec3_1408D8650 operator*(const Vec3_1408D8650& l, float f) { Vec3_1408D8650 t; for (int i = 0; i < 3; ++i) t.a[i] = l.a[i] * f; return t; }
inline float Dot(const Vec3_1408D8650& l, const Vec3_1408D8650& r) { float f = 0.0f; for (int i = 0; i < 3; ++i) f += l.a[i] * r.a[i]; return f; }

struct Quaternion_1400D4D60
{
    float fX;
    float fY;
    float fZ;
    float fW;
};

Vector3_1400D4D60 sub_00000001400D4D60(const Quaternion_1400D4D60& tQuat, const Vector3_1400D4D60& tVector);   // 0x00000001400D4D60

extern const Vector3_1400D4D60 g_000000014165BD90;   // 0x000000014165BD90
extern const Vec3_1408D8650 g_000000014165BDB0;   // 0x000000014165BDB0

struct Camera_1408D8650
{
    unsigned char pad0[0x100];
    Vec3_1408D8650 tPosition;           // 0x100
    Vec3_1408D8650 tOverride;           // 0x10C
    bool bOverride;                     // 0x118
    Quaternion_1400D4D60 tRotation;     // 0x11C

    Vec3_1408D8650 GroundPoint() const;
};

// Where the view ray from the position meets the ground plane (y = 0), or the override point when set.
// 0x00000001408D8650
Vec3_1408D8650 Camera_1408D8650::GroundPoint() const
{
    if (bOverride)
        return tOverride;
    Vec3_1408D8650 tOrigin = tPosition;
    Vec3_1408D8650 tDirection;
    tDirection = sub_00000001400D4D60(tRotation, g_000000014165BD90);
    Vec3_1408D8650 tNormal(0.0f, 1.0f, 0.0f);
    Vec3_1408D8650 tPlane(0.0f, 0.0f, 0.0f);
    Vec3_1408D8650 tResult = g_000000014165BDB0;
    float fDenominator = Dot(tDirection, tNormal);
    if (fDenominator < 0.0f)
    {
        float fT = Dot(tPlane - tOrigin, tNormal) / fDenominator;
        tResult = tDirection * fT + tOrigin;
    }
    return tResult;
}
