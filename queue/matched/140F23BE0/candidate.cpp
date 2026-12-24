// iblis: fp:fast
struct Target_140F22CD0
{
    char pad00[0x10];                       // 0x00
    int nType;                              // 0x10
    char pad14[0x64 - 0x14];                // 0x14
    float fValue;                           // 0x64
    float fScale;                           // 0x68
};
struct Owner_140F22CD0
{
    char pad00[0x12C];                      // 0x00
    bool bReady;                            // 0x12C
    char pad12D[0x140 - 0x12D];             // 0x12D
    char aMember[0x1C8 - 0x140];            // 0x140
    float fMaximum;                         // 0x1C8
    float fAngle;                           // 0x1CC
    float fCurrent;                         // 0x1D0
    float fRatio;                           // 0x1D4
    bool bHalf;                             // 0x1D8
    char pad1D9[0x238 - 0x1D9];             // 0x1D9
    Target_140F22CD0* pTarget;              // 0x238
};
extern "C" double fabs(double);
#pragma intrinsic(fabs)
namespace {
// 0x00000001400AFBD0
__declspec(noinline) float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}
}
struct Transform_140FCA4B0
{
    bool SetAngles();   // 0x0000000140FCA4B0
};
void sub_0000000140F22320(Owner_140F22CD0* pOwner);   // 0x0000000140F22320
struct Object_140F223F0
{
    bool Update();   // 0x0000000140F223F0
};
bool sub_0000000140F224D0(Owner_140F22CD0* pOwner);   // 0x0000000140F224D0
void sub_0000000140F22680(Owner_140F22CD0* pOwner);   // 0x0000000140F22680
void sub_0000000140F22290(Owner_140F22CD0* pOwner);   // 0x0000000140F22290
void Refresh(Owner_140F22CD0* pOwner);   // 0x0000000140F239F0

// Sets the owner up once its fields are filled in: works out the ratio, then applies each value in turn.
// 0x0000000140F23BE0
bool sub_0000000140F23BE0(Owner_140F22CD0* pOwner)
{
    if (pOwner->fMaximum != 0.0f)
        pOwner->fRatio = pOwner->fCurrent / pOwner->fMaximum;
    ((Transform_140FCA4B0*)(pOwner->aMember))->SetAngles();
    sub_0000000140F22320(pOwner);
    ((Object_140F223F0*)pOwner)->Update();
    sub_0000000140F224D0(pOwner);
    float fAngle = [&]()
    {
        float f = sub_00000001400AFBD0(pOwner->fAngle);
        pOwner->fAngle = f;
        return f;
    }();
    Target_140F22CD0* pTarget = pOwner->pTarget;
    if (pTarget)
    {
        switch (pTarget->nType)
        {
        case 3:
        case 4:
        case 5:
            pTarget->fValue = fAngle;
            break;
        default:
            goto Half;
        }
    }
    Refresh(pOwner);
    pTarget = pOwner->pTarget;
Half:
    if (pTarget)
    {
        if (pTarget->nType != 2)
            goto Done;
        pTarget->fScale = pOwner->bHalf ? 0.5f : 1.0f;
    }
    Refresh(pOwner);
Done:

    sub_0000000140F22680(pOwner);
    sub_0000000140F22290(pOwner);
    Refresh(pOwner);
    pOwner->bReady = true;
    return true;
}
