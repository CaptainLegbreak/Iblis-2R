extern "C" double fabs(double);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#pragma intrinsic(fabs)

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400AFBD0
__declspec(noinline) float sub_00000001400AFBD0(float f)
{
    _ReadWriteBarrier();   // non-original: keeps the calls in source order (LTCG kept them so)
    return (float)fabs(f);
}
}

struct Vector3_140F92E60
{
    float x, y, z;
};

// A vector kept as an array (the original's /GS treats it as a buffer).
struct Vec3_140F22680
{
    float a[3];

    Vec3_140F22680() {}
    Vec3_140F22680(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
};

Vec3_140F22680 sub_0000000140E84A40(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140E84A40
// iblis: differs returns the same 12-byte vector, spelled as an array here as the /GS buffer of this function shows
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

struct Target_140F22CD0
{
    char pad00[0x10];                       // 0x00
    int nType;                              // 0x10
    char pad14[0x6C - 0x14];                // 0x14
    Vec3_140F22680 vValue;                  // 0x6C
};

struct Owner_140F22CD0
{
    char pad00[0x1DC];                      // 0x00
    Vec3_140F22680 vScale;                  // 0x1DC
    char pad1E8[0x238 - 0x1E8];             // 0x1E8
    Target_140F22CD0* pTarget;              // 0x238
};

void sub_0000000140F239F0(Owner_140F22CD0* pOwner);   // 0x0000000140F239F0

// Makes the owner's second scale positive, hands it to a type-2 target, then updates the owner (a target of another
// type is left alone and no update is made).
// 0x0000000140F22680
bool sub_0000000140F22680(Owner_140F22CD0* pOwner)
{
    Vec3_140F22680* pScale = &pOwner->vScale;
    Vec3_140F22680 v;
    v.a[0] = sub_00000001400AFBD0(pScale->a[0]);
    v.a[1] = sub_00000001400AFBD0(pOwner->vScale.a[1]);
    v.a[2] = sub_00000001400AFBD0(pOwner->vScale.a[2]);
    *pScale = v;
    Target_140F22CD0* pTarget = pOwner->pTarget;
    if (pTarget)
    {
        if (pTarget->nType != 2)
            return true;
        Vec3_140F22680 vValue = sub_0000000140E84A40(0, g_0000000141E75CBC, pScale, true);
        pTarget->vValue = vValue;
    }
    sub_0000000140F239F0(pOwner);
    return true;
}
