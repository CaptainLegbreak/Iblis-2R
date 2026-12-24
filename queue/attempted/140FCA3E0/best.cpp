struct Vector3_140F92E60
{
    float x, y, z;

    Vector3_140F92E60() {}
    Vector3_140F92E60(const Vector3_140F92E60& tOther) : x(tOther.x), y(tOther.y), z(tOther.z) {}
};

struct Quat_140FCA3E0
{
    float x, y, z, w;

    Quat_140FCA3E0() {}
    Quat_140FCA3E0(const Quat_140FCA3E0& tOther) : x(tOther.x), y(tOther.y), z(tOther.z), w(tOther.w) {}
};

struct Matrix_140FCA3E0
{
    float m[4][4];
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern Vector3_140F92E60 g_0000000142531EA0;   // 0x0000000142531EA0

Vector3_140F92E60 sub_0000000140E84A40(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140E84A40
Quat_140FCA3E0 sub_0000000140E84BD0(int nA, int nB, const void* pSource);   // 0x0000000140E84BD0
Matrix_140FCA3E0 sub_0000000140E62060(const Quat_140FCA3E0& tRotation, const Vector3_140F92E60& tScale);   // 0x0000000140E62060

struct Transform_140FCA3E0
{
    char unk0x00[0x8];
    Quat_140FCA3E0 tRotation;               // 0x08
    char unk0x18[0x58 - 0x18];
    Vector3_140F92E60 tPosition;            // 0x58
};

// Builds the transform's matrix: the converted rotation with the fixed scale, and the converted position.
// 0x0000000140FCA3E0
void sub_0000000140FCA3E0(const Transform_140FCA3E0* pThis, Matrix_140FCA3E0* pOut)
{
    Vector3_140F92E60 tPosition = pThis->tPosition;
    Quat_140FCA3E0 tRotation = pThis->tRotation;
    Vector3_140F92E60 tConverted = sub_0000000140E84A40(0, g_0000000141E75CBC, &tPosition, false);
    Quat_140FCA3E0 tRotated = sub_0000000140E84BD0(0, g_0000000141E75CBC, &tRotation);
    *pOut = sub_0000000140E62060(tRotated, g_0000000142531EA0);
    *reinterpret_cast<Vector3_140F92E60*>(pOut->m[3]) = tConverted;
}
