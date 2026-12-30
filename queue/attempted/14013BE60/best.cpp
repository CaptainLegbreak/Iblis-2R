// Reports an item event for the local player's party entry, with the item's position and quality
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
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    char _unk0x10[0x10];
    int nState;
    char _unk0x24[0xC];
    sub_0000000140C6D100_Link* pNext;
};
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
struct Group_1401FC170
{
    int a[3];                                   // 0x00
};
Group_1401FC170* sub_00000001401FC170(unsigned char nVersion, D2UnitStrc* pItem);   // 0x00000001401FC170
int IsA(void* pUnit, int nType);   // 0x000000014022CD00
D2PathPointStrc sub_0000000140237840(D2UnitStrc* pUnit);   // 0x0000000140237840
void sub_000000014011EBB0(int nId, bool bFlag, int nEvent);   // 0x000000014011EBB0
void sub_0000000140121280(bool bSpecial, unsigned int dwUnitId, int dwMode, int nQuality, D2PathPointStrc tPos, int nEntry,
                          int a7, int a8, int a9, void* a10, void* a11, void* a12);   // 0x0000000140121280

struct PlayerUnit { char unk0x00[8]; unsigned int dwUnitId; };
#define AND &&
#define OR ||

static __forceinline int FindPet(PlayerUnit* pPlayer, int nType, int bAnyState)
{
    if (!pPlayer)
        return -1;
    sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; const unsigned int nOwner = pPlayer->dwUnitId;
    while (pLink)
    {
        if (pLink->nType == nType AND pLink->dwOwnerId == nOwner AND (bAnyState OR pLink->nState == 0))
            return pLink->dwUnitId;
        pLink = pLink->pNext;
    }
    return -1;
}
static __forceinline int ITEMS_GetFileIndex(D2UnitStrc* pItem)
{
    if (!pItem OR pItem->dwUnitType != 4)
        return 0xFF;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return 0xFF;
    return pItemData->nQuality;
}
static __forceinline int UNITS_GetMode(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwAnimMode : 0; }
static __forceinline unsigned int UNITS_GetId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->dwUnitId; }
static __forceinline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit) { return pUnit ? pUnit->nItemsTxtVersion : 0; }
struct Record_1401FC170 { char pad[8]; unsigned char b08; };
static __forceinline bool IsUntradable(D2UnitStrc* pItem)
{
    if (IsA(pItem, 0x12))
        return false;
    Record_1401FC170* pRecord = (Record_1401FC170*)sub_00000001401FC170(UNITS_GetVersion(pItem), pItem);
    if (!pRecord OR pRecord->b08)
        return false;
    return true;
}

// 0x000000014013BE60
void sub_000000014013BE60(D2UnitStrc* pUnit)
{
    const int nPet = FindPet((PlayerUnit*)sub_000000014006B290(g_PlayerIndex), 7, 0);
    sub_000000014011EBB0(nPet, true, 0x5B);
    D2PathPointStrc tPos = sub_0000000140237840(pUnit);
    const int nQuality = ITEMS_GetFileIndex(pUnit); const unsigned int nId = UNITS_GetId(pUnit); const int nMode = UNITS_GetMode(pUnit);
    sub_0000000140121280(IsUntradable(pUnit), nId, nMode, nQuality, tPos, nPet, 1, 0xFF, 0, nullptr, nullptr, nullptr);
}
