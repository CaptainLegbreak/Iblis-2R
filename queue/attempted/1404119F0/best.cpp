const int g_000000014164E120[7] = { 313, 312, 308, 310, 311, 309, 307 }; // 0x000000014164E120

struct Level_1404119F0
{
    char unk0x00[0x120];
    int nValue;                             // 0x120
};

struct Holder_1404119F0
{
    char unk0x00[0x70];
    Level_1404119F0* pLevel;                // 0x70
};

struct Link_1404119F0
{
    char unk0x00[0x08];
    Holder_1404119F0* pHolder;              // 0x08
};

struct Owner_1404119F0
{
    char unk0x00[0x190];
    Link_1404119F0* pLink;                  // 0x190
};

struct Cycle_1404119F0
{
    char unk0x00[0x08];
    Owner_1404119F0* pOwner;                // 0x08
    char unk0x10[0x58 - 0x10];
    unsigned char bFilled;                  // 0x58
    char unk0x59;
    unsigned short nNext;                   // 0x5A
    char unk0x5C[0x6C - 0x5C];
    int aIds[6];                            // 0x6C
};

// 0x00000001404119F0
int sub_00000001404119F0(Cycle_1404119F0* pThis)
{
    Holder_1404119F0* pHolder = pThis->pOwner->pLink->pHolder;
    if (!pHolder || !pHolder->pLevel)
        return 0x133;
    int nSkip = pHolder->pLevel->nValue;
    if (!nSkip)
        return 0x133;
    nSkip -= 0x42;
    if (!pThis->bFilled)
    {
        pThis->bFilled = 1;
        int nCount = 0;
        for (int i = 0; i < 7; ++i)
        {
            if (i != nSkip && nCount < 6)
                pThis->aIds[nCount++] = g_000000014164E120[i];
        }
    }
    if (pThis->nNext == 6)
        pThis->nNext = 0;
    return pThis->aIds[pThis->nNext++];
}
