extern "C" double fabs(double);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#pragma intrinsic(fabs)

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400C7050
__declspec(noinline) float sub_00000001400C7050(float f)
{
    _ReadWriteBarrier();   // non-original: keeps the calls in source order (LTCG kept them so)
    return (float)fabs(f);
}
}

struct Vector3_141017130
{
    float x, y, z;
};

// A vector kept as an array (the original's /GS treats it as a buffer).
struct Vec3_140FA69B0
{
    float a[3];

    Vec3_140FA69B0() {}
    Vec3_140FA69B0(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
};

Vec3_140FA69B0 sub_0000000140F08D70(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140F08D70
// iblis: differs returns the same 12-byte vector, spelled as an array here as the /GS buffer of this function shows
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

struct Target_140FA7000
{
    char pad00[0x10];                       // 0x00
    int nType;                              // 0x10
    char pad14[0x6C - 0x14];                // 0x14
    Vec3_140FA69B0 vValue;                  // 0x6C
};

struct Owner_140FA7000
{
    char pad00[0x1DC];                      // 0x00
    Vec3_140FA69B0 vScale;                  // 0x1DC
    char pad1E8[0x238 - 0x1E8];             // 0x1E8
    Target_140FA7000* pTarget;              // 0x238
};

void sub_0000000140FA7D20(Owner_140FA7000* pOwner);   // 0x0000000140FA7D20

// Makes the owner's second scale positive, hands it to a type-2 target, then updates the owner (a target of another
// type is left alone and no update is made).
// 0x0000000140FA69B0
bool sub_0000000140FA69B0(Owner_140FA7000* pOwner)
{
    Vec3_140FA69B0* pScale = &pOwner->vScale;
    Vec3_140FA69B0 v;
    v.a[0] = sub_00000001400C7050(pScale->a[0]);
    v.a[1] = sub_00000001400C7050(pOwner->vScale.a[1]);
    v.a[2] = sub_00000001400C7050(pOwner->vScale.a[2]);
    *pScale = v;
    Target_140FA7000* pTarget = pOwner->pTarget;
    if (pTarget)
    {
        if (pTarget->nType != 2)
            return true;
        Vec3_140FA69B0 vValue = sub_0000000140F08D70(0, g_0000000141F64F2C, pScale, true);
        pTarget->vValue = vValue;
    }
    sub_0000000140FA7D20(pOwner);
    return true;
}
