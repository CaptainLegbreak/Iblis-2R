extern "C" double fabs(double);
#pragma intrinsic(fabs)

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400AFBD0
__declspec(noinline) float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}
}

struct Vector3_140F92E60
{
    float x, y, z;
};

// A vector kept as an array (the original's /GS treats it as a buffer).
struct Vec3_140F22320
{
    float a[3];

    Vec3_140F22320() {}
    Vec3_140F22320(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
};

Vec3_140F22320 sub_0000000140E84A40(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140E84A40
// iblis: differs returns the same 12-byte vector, spelled as an array here as the /GS buffer of this function shows
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

struct Target_140F22CD0
{
    char pad00[0x10];                       // 0x00
    int nType;                              // 0x10
    char pad14[0x60 - 0x14];                // 0x14
    Vec3_140F22320 vValue;                  // 0x60
};

struct Owner_140F22CD0
{
    char pad00[0x1BC];                      // 0x00
    Vec3_140F22320 vScale;                  // 0x1BC
    char pad1C8[0x238 - 0x1C8];             // 0x1C8
    Target_140F22CD0* pTarget;              // 0x238
};

void sub_0000000140F239F0(Owner_140F22CD0* pOwner);   // 0x0000000140F239F0

// Makes the owner's scale positive, hands it to a type-0 target as its value, then updates the owner.
// 0x0000000140F22320
bool sub_0000000140F22320(Owner_140F22CD0* pOwner)
{
    Vec3_140F22320* pScale = &pOwner->vScale;
    const float fX = sub_00000001400AFBD0(pScale->a[0]);
    const float fY = sub_00000001400AFBD0(pOwner->vScale.a[1]);
    const float fZ = sub_00000001400AFBD0(pOwner->vScale.a[2]);
    Vec3_140F22320 vAbs(fX, fY, fZ); for (int nOnce9 = 1; nOnce9; --nOnce9) {} 
    *pScale = vAbs;
    Target_140F22CD0* pTarget = pOwner->pTarget;
    if (pTarget && pTarget->nType == 0)
    {
        Vec3_140F22320 vValue = sub_0000000140E84A40(0, g_0000000141E75CBC, pScale, true);
        pTarget->vValue = vValue;
    }
    sub_0000000140F239F0(pOwner);
    return true;
}
