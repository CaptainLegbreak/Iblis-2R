#include "D2Assert.h"

struct Unit;
struct StatList;
struct StatRecord;
struct Item_1402CD2F0;
struct StatList_1402CD2F0
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C
    char unk0x20[0x68 - 0x20];
    StatList_1402CD2F0* pNext;              // 0x68
    char unk0x70[0xD0 - 0x70];
    StatList_1402CD2F0* pFirst;             // 0xD0, of an extended list
};
struct Link_1402CD2F0
{
    char unk0x00[0x10];
    Item_1402CD2F0* pNext;                  // 0x10
};
struct ItemData_1402CD2F0
{
    char unk0x00[0xA0];
    Link_1402CD2F0 tLink;                   // 0xA0
};
struct Item_1402CD2F0
{
    int nType;                              // 0x00
    char unk0x04[0x10 - 0x04];
    ItemData_1402CD2F0* pData;              // 0x10
    char unk0x18[0x88 - 0x18];
    StatList_1402CD2F0* pStats;             // 0x88
    char unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};
struct Inventory_1402CD2F0
{
    unsigned int nSignature;                // 0x00
    char unk0x04[0x10 - 0x04];
    Item_1402CD2F0* pFirst;                 // 0x10
};
struct D2DataTablesStrc
{
    char unk0x0000[0x11F0];
    int nSkills;                            // 0x11F0
    char unk0x11F4[0x14F0 - 0x11F4];
    int skillShift;                         // 0x14F0
    int skillMask;                          // 0x14F4
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int BaseStat(StatList*, int, StatRecord*);   // 0x0000000140250EA0
void* sub_000000014027D6D0(Unit*);   // 0x000000014027D6D0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline StatList_1402CD2F0* SkipTo(StatList_1402CD2F0* pList, int nFlag)
{
    while (pList)
    {
        if (pList->nFlags & nFlag)
            break;
        pList = pList->pNext;
    }
    return pList;
}
// The first of the unit's stat lists with the flag.
inline StatList_1402CD2F0* GetStatList(Item_1402CD2F0* pItem, int nFlag)
{
    StatList_1402CD2F0* pStats = pItem->pStats;
    if (!pStats || pStats->nFlags >= 0)
        return nullptr;
    return SkipTo(pStats->pFirst, nFlag);
}
inline StatList_1402CD2F0* GetNextStatList(StatList_1402CD2F0* pList, int nFlag)
{
    if (!pList)
        return nullptr;
    return SkipTo(pList->pNext, nFlag);
}
inline int GetStat(unsigned char nVersion, StatList_1402CD2F0* pList, int nStat, unsigned short nLayer)
{
    if (!pList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(reinterpret_cast<StatList*>(pList), (nStat << 16) + nLayer, pRecord);
}
inline Link_1402CD2F0* ItemLink(Item_1402CD2F0* pItem)
{
    if (!pItem || pItem->nType != 4 || !pItem->pData)
        return nullptr;
    return &pItem->pData->tLink;
}

// Finds the charged skill of the given level on an item or on the items set in it: gives its charges and the stat list
// that holds it.
// 0x00000001402CD2F0
int sub_00000001402CD2F0(Item_1402CD2F0* pItem, int nSkill, int nLevel, int* pCharges, StatList_1402CD2F0** ppList)
{
    if (pCharges)
        *pCharges = 0;
    if (ppList)
        *ppList = nullptr;
    if (!pItem || pItem->nType != 4)
        return 0;
    struct { unsigned char v; } tVersion = { pItem->nVersion };
    const unsigned char& nVersion = tVersion.v;
    if (nSkill < 0 || nSkill >= DATATBLS_GetDataTables(nVersion)->nSkills)
        return 0;
    if (nLevel <= 0 || nLevel >= 64)
        return 0;
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    const int nLayer = (nSkill << pTables->skillShift) + (nLevel & pTables->skillMask);
    StatList_1402CD2F0* pList = pItem->pStats;
    Inventory_1402CD2F0* pInventory;
    if (pList && pList->nFlags < 0)
    {
        for (pList = pList->pFirst; pList; pList = pList->pNext)
        {
            if (pList->nFlags & 0x40)
                goto Charged;   // non-original: retail has the charged lists' loop behind the end of the function
        }
    }
Inventory:
    pInventory = static_cast<Inventory_1402CD2F0*>(sub_000000014027D6D0(reinterpret_cast<Unit*>(pItem)));
    if (pInventory && pInventory->nSignature == 0x1020304)
    {
        for (Item_1402CD2F0* pCurrent = pInventory->pFirst; pCurrent;)
        {
            Item_1402CD2F0* pSelected = pCurrent;
            if (pCurrent->nType != 4)
                pSelected = nullptr;
            if (sub_00000001402CD2F0(pSelected, nSkill, nLevel, pCharges, ppList))
                return 1;
            Link_1402CD2F0* pLink = ItemLink(pCurrent);
            if (!pLink)
                break;
            pCurrent = pLink->pNext;
        }
    }
    return 0;
Charged:
    while (pList)
    {
        int nCharges = GetStat(nVersion, pList, 204, (unsigned short)nLayer);
        if (nCharges)
        {
            if (pCharges)
                *pCharges = (unsigned char)nCharges;
            if (ppList)
                *ppList = pList;
            return 1;
        }
        pList = GetNextStatList(pList, 0x40);
    }
    goto Inventory;
}
