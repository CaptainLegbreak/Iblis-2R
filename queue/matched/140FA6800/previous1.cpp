// iblis: fp:fast
struct Target_140FA7000
{
    char pad00[0x10];                       // 0x00
    int nType;                              // 0x10
    char pad14[0x64 - 0x14];                // 0x14
    float fValue;                           // 0x64
    float fScale;                           // 0x68
};

struct Owner_140FA7000
{
    char pad00[0x1C8];                      // 0x00
    float fMaximum;                         // 0x1C8
    char pad1CC[0x1D0 - 0x1CC];             // 0x1CC
    float fCurrent;                         // 0x1D0
    float fRatio;                           // 0x1D4
    bool bHalf;                             // 0x1D8
    char pad1D9[0x217 - 0x1D9];             // 0x1D9
    bool bUpdating;                         // 0x217
    char pad218[0x238 - 0x218];             // 0x218
    Target_140FA7000* pTarget;              // 0x238
};

void sub_0000000140FA31B0(Owner_140FA7000* pOwner, const float& fRatio);   // 0x0000000140FA31B0
void sub_0000000140FA7D20(Owner_140FA7000* pOwner);   // 0x0000000140FA7D20

// Refreshes the owner after its current value changed: fails when the value is past the maximum; otherwise (unless
// already updating) passes on the new ratio when it changed, copies the value to the target for its type and updates.
// 0x0000000140FA6800
bool sub_0000000140FA6800(Owner_140FA7000* pOwner)
{
    if (pOwner->fCurrent > pOwner->fMaximum)
        return false;

    const bool bWasUpdating = pOwner->bUpdating;
    pOwner->bUpdating = true;
    if (!bWasUpdating)
    {
        float fRatio = pOwner->fMaximum > 0.0f ? pOwner->fCurrent / pOwner->fMaximum : 0.0f;
        if (fRatio != pOwner->fRatio)
            sub_0000000140FA31B0(pOwner, fRatio);
    }

    if (Target_140FA7000* pTarget = pOwner->pTarget)
    {
        switch (pTarget->nType)
        {
        case 1:
        case 2:
            pTarget->fValue = pOwner->fCurrent;
            break;
        case 3:
        case 4:
            pTarget->fScale = pOwner->fCurrent;
            break;
        default:
            return true;
        }
    }
    sub_0000000140FA7D20(pOwner);
    pOwner->bUpdating = bWasUpdating;
    return true;
}
