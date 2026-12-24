extern "C" double fabs(double);
#pragma intrinsic(fabs)

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400C7050
__declspec(noinline) float sub_00000001400C7050(float f)
{
    return (float)fabs(f);
}
}

struct Vector3_141017130
{
    float x, y, z;
};

// A vector kept as an array (the original's /GS treats it as a buffer).
struct Vec3_140FA6650
{
    float a[3];

    Vec3_140FA6650() {}
    Vec3_140FA6650(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
};

Vec3_140FA6650 sub_0000000140F08D70(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140F08D70
// iblis: differs returns the same 12-byte vector, spelled as an array here as the /GS buffer of this function shows
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

struct Target_140FA7000
{
    char pad00[0x10];                       // 0x00
    int nType;                              // 0x10
    char pad14[0x60 - 0x14];                // 0x14
    Vec3_140FA6650 vValue;                  // 0x60
};

struct Owner_140FA7000
{
    char pad00[0x1BC];                      // 0x00
    Vec3_140FA6650 vScale;                  // 0x1BC
    char pad1C8[0x238 - 0x1C8];             // 0x1C8
    Target_140FA7000* pTarget;              // 0x238
};

void sub_0000000140FA7D20(Owner_140FA7000* pOwner);   // 0x0000000140FA7D20

inline Vec3_140FA6650 Abs_140FA6650(const Vec3_140FA6650& t)
{
    Vec3_140FA6650 v;
    for (int i = 0; i < 3; ++i)
        v.a[i] = sub_00000001400C7050(t.a[i]);
    return v;
}

// Makes the owner's scale positive, hands it to a type-0 target as its value, then updates the owner.
// 0x0000000140FA6650
bool sub_0000000140FA6650(Owner_140FA7000* pOwner)
{
    Vec3_140FA6650* pScale = &pOwner->vScale;
    Vec3_140FA6650 vAbs = Abs_140FA6650(pOwner->vScale);
    *pScale = vAbs;
    Target_140FA7000* pTarget = pOwner->pTarget;
    if (pTarget && pTarget->nType == 0)
    {
        Vec3_140FA6650 vValue = sub_0000000140F08D70(0, g_0000000141F64F2C, pScale, true);
        pTarget->vValue = vValue;
    }
    sub_0000000140FA7D20(pOwner);
    return true;
}
