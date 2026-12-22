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
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
D2UnitStrc* sub_0000000140073B10(int);   // 0x0000000140073B10
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
int IsA(void*,int); // 0x0000000140273980

// The local player's hired companion (the inlined 0x140CEDC90).
inline D2UnitStrc* GetCompanion_14016A0A0()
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

// Whether the object is of type 0x4D, 0x51 or 0x52; when the flag at 0x141EBE4B7 is set, only while the player also
// has a companion.
// 0x000000014016A0A0
bool sub_000000014016A0A0(void* pObject)
{
    bool bMatch = IsA(pObject, 0x4D) || IsA(pObject, 0x51)
        || IsA(pObject, 0x52);
    if (g_0000000141EBE4B7 && !GetCompanion_14016A0A0())
        return false;
    return bMatch;
}
