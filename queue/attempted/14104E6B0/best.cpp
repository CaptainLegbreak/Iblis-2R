struct Vector3_141017130
{
    float x, y, z;

    Vector3_141017130() {}
    Vector3_141017130(const Vector3_141017130& tOther) : x(tOther.x), y(tOther.y), z(tOther.z) {}
};

struct Quat_14104E6B0
{
    float x, y, z, w;

    Quat_14104E6B0() {}
    Quat_14104E6B0(const Quat_14104E6B0& tOther) : x(tOther.x), y(tOther.y), z(tOther.z), w(tOther.w) {}
};

struct Matrix_14104E6B0
{
    float m[4][4];
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern Vector3_141017130 g_0000000142621A00;   // 0x0000000142621A00

Vector3_141017130 sub_0000000140F08D70(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140F08D70
Quat_14104E6B0 sub_0000000140F08F00(int nA, int nB, const void* pSource);   // 0x0000000140F08F00
Matrix_14104E6B0 sub_0000000140EE6330(const Quat_14104E6B0& tRotation, const Vector3_141017130& tScale);   // 0x0000000140EE6330

struct Transform_14104E6B0
{
    char unk0x00[0x8];
    Quat_14104E6B0 tRotation;               // 0x08
    char unk0x18[0x58 - 0x18];
    Vector3_141017130 tPosition;            // 0x58
};

// Builds the transform's matrix: the converted rotation with the fixed scale, and the converted position.
// 0x000000014104E6B0
void sub_000000014104E6B0(const Transform_14104E6B0* pThis, Matrix_14104E6B0* pOut)
{
    Vector3_141017130 tPosition = pThis->tPosition;
    Quat_14104E6B0 tRotation = pThis->tRotation;
    Vector3_141017130 tConverted = sub_0000000140F08D70(0, g_0000000141F64F2C, &tPosition, false);
    Quat_14104E6B0 tRotated = sub_0000000140F08F00(0, g_0000000141F64F2C, &tRotation);
    *pOut = sub_0000000140EE6330(tRotated, g_0000000142621A00);
    *reinterpret_cast<Vector3_141017130*>(pOut->m[3]) = tConverted;
}
