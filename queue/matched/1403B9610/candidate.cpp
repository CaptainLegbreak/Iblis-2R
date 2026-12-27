// Hands out ids from a list of six in turn. The list is made on first use from the seven ids, without the one that belongs
// to the owner's present level.
extern const int g_0000000141574110[7] = { 313, 312, 308, 310, 311, 309, 307 };   // 0x0000000141574110

struct Level_1403B9610
{
    char _unk0x00[0x120];
    int nValue;                             // 0x120
};

struct Holder_1403B9610
{
    char _unk0x00[0x70];
    Level_1403B9610* pLevel;                // 0x70
};

struct Link_1403B9610
{
    char _unk0x00[0x08];
    Holder_1403B9610* pHolder;              // 0x08
};

struct Owner_1403B9610
{
    char _unk0x00[0x190];
    Link_1403B9610* pLink;                  // 0x190
};

struct Cycle_1403B9610
{
    char _unk0x00[0x38];
    bool bFilled;                           // 0x38
    char _unk0x39[0x1];
    unsigned short nNext;                   // 0x3A
    char _unk0x3C[0x10];
    int aIds[6];                            // 0x4C
};

struct Speaker_1403B9610
{
    char _unk0x00[0x8];
    Owner_1403B9610* pOwner;                // 0x08
    char _unk0x10[0x10];
    Cycle_1403B9610 tCycle;                 // 0x20
};

inline int GetLevel(const Holder_1403B9610* pHolder)
{
    if (!pHolder || !pHolder->pLevel)
        return 0;
    return pHolder->pLevel->nValue;
}

// 0x00000001403B9610
int sub_00000001403B9610(Speaker_1403B9610* pThis)
{
    const int nLevel = GetLevel(pThis->pOwner->pLink->pHolder);
    if (nLevel != 0)
    {
        const int nSkip = nLevel - 66;
        Cycle_1403B9610* pCycle = &pThis->tCycle;
        if (!pCycle->bFilled)
        {
            pCycle->bFilled = true;
            int nCount = 0;
            int nId = 0;
            for (int i = 0; i < 7; ++i)
            {
                if (nId == nSkip)
                {
                    ++nId;
                    continue;
                }
                if (nId < 7 && nCount < 6)
                {
                    pCycle->aIds[nCount] = g_0000000141574110[nId];
                    ++nCount;
                    ++nId;
                }
            }
        }
        if (pCycle->nNext == 6)
            pCycle->nNext = 0;
        const int nResult = pCycle->aIds[pCycle->nNext];
        ++pCycle->nNext;
        return nResult;
    }
    return 307;
}
