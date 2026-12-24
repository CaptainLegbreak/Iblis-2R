struct Target_140F22CD0
{
    char pad00[0x10];                       // 0x00
    int nType;                              // 0x10
    char pad14[0x54];                       // 0x14
    float fScale;                           // 0x68
};

struct Owner_140F22CD0
{
    char pad00[0x1D8];                      // 0x00
    bool bHalf;                             // 0x1D8
    char pad1D9[0x5F];                      // 0x1D9
    Target_140F22CD0* pTarget;              // 0x238
};

void Refresh(Owner_140F22CD0* pOwner);   // 0x0000000140F239F0

// 0x0000000140F22620
bool sub_0000000140F22620(Owner_140F22CD0* pOwner)
{
    Target_140F22CD0* pTarget = pOwner->pTarget;
    if (pTarget)
    {
        if (pTarget->nType != 2)
            return true;
        pTarget->fScale = pOwner->bHalf ? 0.5f : 1.0f;
    }
    Refresh(pOwner);
    return true;
}
