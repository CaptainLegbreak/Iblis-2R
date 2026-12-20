struct D2UnitStrc
{
    unsigned char pad0[8];
    unsigned int id;
};

struct sub_0000000140CEDC90_Link
{
    unsigned char pad0[4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    unsigned char pad10[0x10];
    int nState;
    unsigned char pad24[0xC];
    sub_0000000140CEDC90_Link* pNext;
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern sub_0000000140CEDC90_Link* g_0000000141ED9CA8;   // 0x0000000141ED9CA8
D2UnitStrc* sub_0000000140073B10(int);   // 0x0000000140073B10
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30

// 0x0000000140CEDC90
D2UnitStrc* sub_0000000140CEDC90()
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
        return nullptr;
    sub_0000000140CEDC90_Link* pLink = g_0000000141ED9CA8;
    unsigned int dwOwnerId = pPlayer->id;
    for (; pLink; pLink = pLink->pNext)
    {
        if (pLink->nType == 7 && pLink->dwOwnerId == dwOwnerId && pLink->nState == 0)
            break;
    }
    if (!pLink || pLink->dwUnitId == 0xFFFFFFFF)
        return nullptr;
    return sub_000000014006DD30(pLink->dwUnitId, 1);
}
