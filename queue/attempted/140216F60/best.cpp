#include "D2Assert.h"
// Finds an identified set item of the given set in an inventory, skipping items worn in body locations 1, 2 and 5
// and above and items whose node position is not 1, 3 or 4.

struct Unit_140216F60;

struct ItemExtra_140216F60
{
    char pad00[0x10];
    Unit_140216F60* pNextItem;              // 0x10
    char pad18[0x01];
    unsigned char nNodePos;                 // 0x19
};

struct ItemData_140216F60
{
    int nQuality;                           // 0x00
    char pad04[0x14];
    unsigned int dwFlags;                   // 0x18
    char pad1C[0x18];
    int nFileIndex;                         // 0x34
    char pad38[0x1D];
    unsigned char nBodyLoc;                 // 0x55
    char pad56[0x4A];
    ItemExtra_140216F60 tExtra;             // 0xA0
};

struct Unit_140216F60
{
    int nType;                              // 0x00
    char pad04[0x0C];
    ItemData_140216F60* pItemData;          // 0x10
    char pad18[0x1A5];
    unsigned char nVersion;                 // 0x1BD
};

struct Inventory_140216F60
{
    unsigned int dwSignature;               // 0x00
    char pad04[0x0C];
    Unit_140216F60* pFirstItem;             // 0x10
};

struct SetItemsTxt_140216F60
{
    short nSetId;                           // 0x00
    char pad02[0x1CA];
};

struct D2DataTablesStrc
{
    char unk0x00[0x13C8];
    SetItemsTxt_140216F60* pSetItemsTxt;    // 0x13C8
    unsigned long long nSetItemsTxtRecords; // 0x13D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

static inline SetItemsTxt_140216F60* GetSetItemsTxtRecord_140216F60(unsigned char nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nSetItemsTxtRecords)
            return &pDataTables->pSetItemsTxt[nId];
    }
    return nullptr;
}

static inline Unit_140216F60* GetNextItem_140216F60(Unit_140216F60* pItem)
{
    if (pItem->nType != 4)
        return nullptr;
    ItemData_140216F60* pData = pItem->pItemData;
    if (!pData)
        return nullptr;
    ItemExtra_140216F60* pExtra = &pData->tExtra;
    if (!pExtra)
        return nullptr;
    return pExtra->pNextItem;
}

static inline ItemData_140216F60* GetItemData_140216F60(Unit_140216F60* pItem)
{
    if (pItem && pItem->nType == 4)
        return pItem->pItemData;
    return nullptr;
}

// 0x0000000140216F60
Unit_140216F60* sub_0000000140216F60(Inventory_140216F60* pInventory, int nSetId)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;

    for (Unit_140216F60* pItem = pInventory->pFirstItem; pItem; pItem = GetNextItem_140216F60(pItem))
    {
        ItemData_140216F60* pData = GetItemData_140216F60(pItem);
        if (!pData || pData->nQuality != 5 || !(pData->dwFlags & 0x10))
            continue;
        unsigned char nBodyLoc = pData->nBodyLoc;
        if ((nBodyLoc >= 1 && nBodyLoc <= 2) || (nBodyLoc >= 5 && nBodyLoc <= 254))
            continue;
        ItemExtra_140216F60* pExtra = &pData->tExtra;
        if (!pExtra)
            continue;
        unsigned char nNodePos = pExtra->nNodePos;
        if (nNodePos < 1 || nNodePos > 4 || nNodePos == 2)
            continue;
        int nFileIndex = pData->nFileIndex;
        SetItemsTxt_140216F60* pRecord = GetSetItemsTxtRecord_140216F60(pItem->nVersion, nFileIndex);
        if (pRecord && pRecord->nSetId == nSetId)
            return pItem;
    }
    return nullptr;
}
