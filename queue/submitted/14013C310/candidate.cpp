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

struct Record_140214DE0
{
    unsigned char aUnk000[0x12E];
    short wType;                     // 0x12E
    unsigned char aUnk130[0x17];
    unsigned char hasInventory;      // 0x147
};

struct Record_140226B90
{
    unsigned char aUnk00[0xE6];
    unsigned char enabled;           // 0xE6
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
int ITEMSIsA(void* pItem, int nType);   // 0x000000014022CD00
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
Record_140226B90* sub_0000000140226B90(unsigned char nVersion, int nType);   // 0x0000000140226B90
void* GetPlayerData(Unit* pUnit);   // 0x0000000140236970
unsigned char sub_000000014022BC50(Unit* item);   // 0x000000014022BC50
unsigned char sub_000000014022BD80(Unit* pItem);   // 0x000000014022BD80
// iblis: differs the original keeps only the low byte of the result, from al
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
bool sub_000000014022C530(Unit* pUnit, int nType, Unit* pExclude);   // 0x000000014022C530
bool sub_000000014022C110(Unit* u, int type);   // 0x000000014022C110
void UNITSND_PlayPlayerSpeech(int* pUnit, int nValue);   // 0x000000014011E210

inline int CheckItemFlag(Unit* pItem, unsigned int dwFlag)
{
    if (pItem->type != 4 || !pItem->data)
        return 0;
    return pItem->data->flags & dwFlag;
}
inline int HasInventoryValue(Unit* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->tableIndex, pItem->classId);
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
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->tableIndex, pItem->classId);
    if (!pRecord)
        return -1;
    return pRecord->wType;
}
bool sub_000000014022C090(Unit* pItem);   // 0x000000014022C090
inline bool IsTypeEnabled(Unit* pItem)
{
    if (pItem->type != 4)
        return false;
    const int nType = GetItemType(pItem);
    if (!nType)
        return false;
    Record_140226B90* pRecord = sub_0000000140226B90(pItem->tableIndex, nType);
    return pRecord && pRecord->enabled;
}
inline unsigned char GetInventoryPage(Unit* pItem)
{
    if (pItem->type != 4 || !pItem->data)
        return 0xFF;
    return pItem->data->page;
}

// Whether a socket filler may not go into an item because the player already has one of its kind.
// 0x000000014013C310
bool sub_000000014013C310(Unit* pFiller, Unit* pItem, bool bSilent)
{
    if (!pFiller || !pItem || g_0000000141DDF000[0x16] || !ITEMSIsA(pFiller, 0x35))
        return false;
    if (!CheckItemFlag(pItem, 0x800) || !CheckItemFlag(pItem, 0x10) || CheckItemFlag(pItem, 0x100))
        return false;
    // Non-original: the compare through memory keeps the flag as a value, as the original does.
    const int nHas = HasInventory(pItem), nNone = 0;
    if (memcmp(&nHas, &nNone, 4) == 0 || !GetPlayerData(pItem) || !sub_000000014022BC50(pItem))
        return false;
    if (GetInventoryItemCount((Inventory*)GetPlayerData(pItem)) >= sub_000000014022BD80(pItem))
        return false;
    if (!sub_000000014022C090(pFiller))
        return true;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pFiller->tableIndex, pFiller->classId);
    if (!pRecord)
        return true;
    const int nType = pRecord->wType;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    bool bFound;
    if (pItem->mode == 1 && GetInventoryPage(pItem) == 0xFF)
        bFound = sub_000000014022C530(pPlayer, nType, nullptr);
    else
        bFound = sub_000000014022C110(pItem, nType);
    if (!bFound)
        return true;
    if (!bSilent)
        UNITSND_PlayPlayerSpeech((int*)pPlayer, 0x14);
    return false;
}
