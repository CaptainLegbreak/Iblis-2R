// 0x000000014016A150  report an item event for the local player's party entry, with the item's position and quality
struct D2PathPointStrc { unsigned short X, Y; };
struct D2ItemDataStrc
{
    char unk0x00[0x55];
    unsigned char nQuality;                 // 0x55
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    int dwAnimMode;                         // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct sub_0000000140CEDC90_Link
{
    char _unk0x00[0x4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    char _unk0x10[0x10];
    int nState;
    char _unk0x24[0xC];
    sub_0000000140CEDC90_Link* pNext;
};
extern sub_0000000140CEDC90_Link* g_0000000141ED9CA8;   // 0x0000000141ED9CA8
struct Group_1402414C0
{
    int a[3];                                   // 0x00
};
Group_1402414C0* sub_00000001402414C0(unsigned char nVersion, D2UnitStrc* pItem);   // 0x00000001402414C0
int IsA(void* pUnit, int nType);   // 0x0000000140273980
D2PathPointStrc sub_000000014027E790(D2UnitStrc* pUnit);   // 0x000000014027E790
void sub_0000000140143FD0(int nId, bool bFlag, int nEvent);   // 0x0000000140143FD0
void sub_000000014014AD20(bool bSpecial, unsigned int dwUnitId, int dwMode, unsigned char nQuality, D2PathPointStrc tPos, int nEntry,
                          int a7, int a8, int a9, void* a10, void* a11, void* a12);   // 0x000000014014AD20

// 0x000000014016A150
void sub_000000014016A150(D2UnitStrc* pUnit)
{
    unsigned int dwUnitId = 0xFFFFFFFF;
    int nEntry = -1;
    struct PlayerUnit { char unk0x00[8]; unsigned int dwUnitId; };
    PlayerUnit* pPlayer = (PlayerUnit*)sub_0000000140073B10(g_PlayerIndex);
    if (pPlayer)
    {
        for (sub_0000000140CEDC90_Link* pLink = g_0000000141ED9CA8; pLink; pLink = pLink->pNext)
        {
            if (pLink->nType == 7 && pLink->dwOwnerId == pPlayer->dwUnitId && pLink->nState == 0)
            {
                nEntry = pLink->dwUnitId;
                break;
            }
        }
    }
    sub_0000000140143FD0(nEntry, true, 0x5B);
    D2PathPointStrc tPos = sub_000000014027E790(pUnit);
    unsigned char nQuality = 0xFF;
    if (pUnit && pUnit->dwUnitType == 4 && pUnit->pItemData)
        nQuality = pUnit->pItemData->nQuality;
    int dwMode = 0;
    if (pUnit)
    {
        dwMode = pUnit->dwAnimMode;
        dwUnitId = pUnit->dwUnitId;
    }
    bool bSpecial;
    if (IsA(pUnit, 0x12))
        bSpecial = false;
    else
    {
        Group_1402414C0* pGroup = sub_00000001402414C0(pUnit ? pUnit->nItemsTxtVersion : 0, pUnit);
        bSpecial = pGroup && (unsigned char)pGroup->a[2] == 0;
    }
    sub_000000014014AD20(bSpecial, dwUnitId, dwMode, nQuality, tPos, nEntry, 1, 0xFF, 0, nullptr, nullptr, nullptr);
}
