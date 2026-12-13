struct Target_140FA7000
{
    char pad00[0x10];                       // 0x00
    int nType;                              // 0x10
    char pad14[0x54];                       // 0x14
    float fScale;                           // 0x68
};

struct Owner_140FA7000
{
    char pad00[0x1D8];                      // 0x00
    bool bHalf;                             // 0x1D8
    char pad1D9[0x5F];                      // 0x1D9
    Target_140FA7000* pTarget;              // 0x238
};

void sub_0000000140FA7D20(Owner_140FA7000* pOwner);   // 0x0000000140FA7D20

// 0x0000000140FA6950
bool sub_0000000140FA6950(Owner_140FA7000* pOwner)
{
    Target_140FA7000* pTarget = pOwner->pTarget;
    if (pTarget)
    {
        if (pTarget->nType != 2)
            return true;
        pTarget->fScale = pOwner->bHalf ? 0.5f : 1.0f;
    }
    sub_0000000140FA7D20(pOwner);
    return true;
}
