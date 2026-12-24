struct D2UnitStrc
{
    unsigned char pad0[8];
    unsigned int id;
};

struct sub_0000000140C6D100_Link
{
    unsigned char pad0[4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    unsigned char pad10[0x10];
    int nState;
    unsigned char pad24[0xC];
    sub_0000000140C6D100_Link* pNext;
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
D2UnitStrc* sub_000000014006B290(int);   // 0x000000014006B290
D2UnitStrc* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470

// 0x0000000140C6D100
D2UnitStrc* sub_0000000140C6D100()
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return nullptr;
    sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0;
    unsigned int dwOwnerId = pPlayer->id;
    for (; pLink; pLink = pLink->pNext)
    {
        if (pLink->nType == 7 && pLink->dwOwnerId == dwOwnerId && pLink->nState == 0)
            break;
    }
    if (!pLink || pLink->dwUnitId == 0xFFFFFFFF)
        return nullptr;
    return sub_0000000140067470(pLink->dwUnitId, 1);
}
