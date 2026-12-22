#include <cstring>
struct ItemRef
{
    unsigned char aUnk00[0x10];
    void* pNext;                     // 0x10
};

struct ItemData
{
    unsigned char aUnk00[0x18];
    unsigned int flags;              // 0x18
    unsigned char aUnk1C[0x39];
    unsigned char page;              // 0x55
};

struct Unit
{
    int type;                        // 0x00
    unsigned int classId;            // 0x04
    int nId;                         // 0x08
    int mode;                        // 0x0C
    ItemData* data;                  // 0x10
    unsigned char aUnk18[0x1A5];
    unsigned char tableIndex;        // 0x1BD
};

struct Inventory
{
    unsigned int signature;        // 0x00
    unsigned char aUnk04[0x48];
    int nItemCount;                  // 0x4C
};

struct Record_14025BCE0
{
    unsigned char aUnk000[0x12E];
    short wType;                     // 0x12E
    unsigned char aUnk130[0x17];
    unsigned char hasInventory;      // 0x147
};

struct Record_14026DAD0
{
    unsigned char aUnk00[0xE6];
    unsigned char enabled;           // 0xE6
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
bool sub_00000001400A03E0(int nPanel);   // 0x00000001400A03E0
int IsA(void* pItem, int nType);   // 0x0000000140273980
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
Record_14026DAD0* sub_000000014026DAD0(unsigned char nVersion, int nType);   // 0x000000014026DAD0
void* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0
unsigned char sub_0000000140272940(Unit* item);   // 0x0000000140272940
unsigned char sub_0000000140272A50(Unit* pItem);   // 0x0000000140272A50
// iblis: differs the original keeps only the low byte of the result, from al
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
bool sub_00000001402731C0(Unit* pUnit, int nType, Unit* pExclude);   // 0x00000001402731C0
bool sub_0000000140272DF0(Unit* u, int type);   // 0x0000000140272DF0
void sub_0000000140143630(int* pUnit, int nValue);   // 0x0000000140143630

inline int CheckItemFlag(Unit* pItem, unsigned int dwFlag)
{
    if (pItem->type != 4 || !pItem->data)
        return 0;
    return pItem->data->flags & dwFlag;
}
inline int HasInventoryValue(Unit* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
    if (!pRecord)
        return 0;
    return pRecord->hasInventory;
}
inline int HasInventory(Unit* pItem)
{
    return HasInventoryValue(pItem);
}
inline unsigned int GetInventoryItemCount(Inventory* pInventory)
{
    unsigned long long nCount = 0;
    if (pInventory && pInventory->signature == 0x1020304)
        nCount = pInventory->nItemCount;
    return (unsigned int)nCount;
}
inline int GetItemType(Unit* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
    if (!pRecord)
        return -1;
    return pRecord->wType;
}
inline bool IsTypeEnabled(Unit* pItem)
{
    if (pItem->type != 4)
        return false;
    const int nType = GetItemType(pItem);
    if (!nType)
        return false;
    Record_14026DAD0* pRecord = sub_000000014026DAD0(pItem->tableIndex, nType);
    return pRecord && pRecord->enabled;
}
inline unsigned char GetInventoryPage(Unit* pItem)
{
    if (pItem->type != 4 || !pItem->data)
        return 0xFF;
    return pItem->data->page;
}

// Whether a socket filler may not go into an item because the player already has one of its kind.
// 0x000000014016A5D0
bool sub_000000014016A5D0(Unit* pFiller, Unit* pItem, bool bSilent)
{
    if (!pFiller || !pItem || sub_00000001400A03E0(0x16) || !IsA(pFiller, 0x35))
        return false;
    if (!CheckItemFlag(pItem, 0x800) || !CheckItemFlag(pItem, 0x10) || CheckItemFlag(pItem, 0x100))
        return false;
    // Non-original: the compare through memory keeps the flag as a value, as the original does.
    const int nHas = HasInventory(pItem), nNone = 0;
    if (memcmp(&nHas, &nNone, 4) == 0 || !GetPlayerData(pItem) || !sub_0000000140272940(pItem))
        return false;
    if (GetInventoryItemCount((Inventory*)GetPlayerData(pItem)) >= sub_0000000140272A50(pItem))
        return false;
    if (!IsTypeEnabled(pFiller))
        return true;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pFiller->tableIndex, pFiller->classId);
    if (!pRecord)
        return true;
    const int nType = pRecord->wType;
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    bool bFound;
    if (pItem->mode == 1 && GetInventoryPage(pItem) == 0xFF)
        bFound = sub_00000001402731C0(pPlayer, nType, nullptr);
    else
        bFound = sub_0000000140272DF0(pItem, nType);
    if (!bFound)
        return true;
    if (!bSilent)
        sub_0000000140143630((int*)pPlayer, 0x14);
    return false;
}
