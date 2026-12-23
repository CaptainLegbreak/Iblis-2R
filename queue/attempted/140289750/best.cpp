// Iblis-Codex: INVENTORY_GetItemSaveGfxInfo (Source/D2Common/INVENTORY/Inventory.cpp).
#include "D2Assert.h"
#include <stdint.h>

struct Unit;
struct D2UnitStrc;
struct ItemExtra
{
    char aPad00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
struct ItemData
{
    char aPad00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    char aPad55[0x4B];
    ItemExtra tExtra;                       // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    ItemData* pItemData;                    // 0x010
    char aPad018[0x1A5];
    unsigned char nVersion;                 // 0x1BD
};
struct Inventory
{
    int signature;                          // 0x00
    char aPad04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
};
struct AppearanceSix
{
    unsigned char nHead;                    // 0x00
    unsigned char nTorso;                   // 0x01
    unsigned char nLegs;                    // 0x02
    unsigned char nRightArm;                // 0x03
    unsigned char nLeftArm;                 // 0x04
    unsigned char nSpecial;                 // 0x05
};
struct Record_14025BCE0
{
    char aPad00[0x125];
    unsigned char aParts[6];                // 0x125
    char aPad12B[3];
    short wType;                            // 0x12E
    char aPad130[0x90];
};
struct ArmTypeRecord
{
    char aPad00[0x20];
    unsigned int dwToken;                   // 0x20
};
struct D2DataTablesStrc
{
    char aPad0000[0x1370];
    int nItemTypesTxtRecordCount;           // 0x1370
    char aPad1374[0xC];
    int nItemTypesEquivStride;              // 0x1380
    unsigned int* pItemTypesEquivTable;     // 0x1388
    char aPad1390[0x230];
    Record_14025BCE0* pRecords;             // 0x15C0
    uint32_t nRecords;                      // 0x15C8
    char aPad15CC[0x4C4];
    ArmTypeRecord* pArmTypes;               // 0x1A90
    unsigned long long nArmTypes;           // 0x1A98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
struct ComponentCode
{
    unsigned int dwCode;                    // 0x00
    int n04;                                // 0x04
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern ComponentCode g_0000000141EDB250[];   // 0x0000000141EDB250

void* sub_000000014027D6D0(Unit* pUnitArg);   // 0x000000014027D6D0
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
unsigned int sub_00000001402D74D0(unsigned char kind, const unsigned char* p);   // 0x00000001402D74D0
void sub_0000000140288CB0(unsigned char nVersion);   // 0x0000000140288CB0
void* sub_00000001402742C0(D2UnitStrc* pPlayer, D2UnitStrc* pItem, unsigned char* pColor, int nTransType);   // 0x00000001402742C0
void sub_0000000140289460(D2UnitStrc* pUnit, unsigned char* pComponents, unsigned char* pColors, D2UnitStrc* pItem);   // 0x0000000140289460

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
__forceinline Record_14025BCE0* DATATBLS_GetItemsTxtRecord(unsigned char nVersion, unsigned int nItemId)
{
    D2DataTablesStrc* const pTables = DATATBLS_GetDataTables(nVersion);
    if (nItemId >= pTables->nRecords)
        return nullptr;
    return &pTables->pRecords[nItemId];
}
__forceinline ArmTypeRecord* DATATBLS_GetArmTypeTxtRecord(unsigned char nVersion, unsigned int nId)
{
    D2DataTablesStrc* const pTables = DATATBLS_GetDataTables(nVersion);
    if (nId < pTables->nArmTypes)
        return &pTables->pArmTypes[nId];
    return nullptr;
}
__forceinline int ITEMS_CheckTypeEquivalenceFromLUT(unsigned int* pEquivalenceLUT, int nItemType)
{
    return pEquivalenceLUT[nItemType >> 5] & (1 << (nItemType & 0x1F));
}
__forceinline int ITEMS_CheckType(unsigned char nVersion, int nItemType1, int nItemType2)
{
    if (nItemType1 >= 0 && nItemType1 < DATATBLS_GetDataTables(nVersion)->nItemTypesTxtRecordCount && nItemType2 >= 0 && nItemType2 < DATATBLS_GetDataTables(nVersion)->nItemTypesTxtRecordCount)
        return ITEMS_CheckTypeEquivalenceFromLUT(DATATBLS_GetDataTables(nVersion)->pItemTypesEquivTable + nItemType1 * DATATBLS_GetDataTables(nVersion)->nItemTypesEquivStride, nItemType2);
    return 0;
}
__forceinline unsigned char ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    if (!pItem->pItemData)
        return 0;
    return pItem->pItemData->nBodyLoc;
}
__forceinline void INVENTORY_GetArmorComponents(D2UnitStrc* pItem, AppearanceSix* pAppearance)
{
    Record_14025BCE0* const pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    const AppearanceSix tParts = { pRecord->aParts[0], pRecord->aParts[1], pRecord->aParts[2], pRecord->aParts[3], pRecord->aParts[4], pRecord->aParts[5] };
    *pAppearance = tParts;
}
__forceinline bool COMPOSIT_IsArmorComponent(unsigned char nSlot)
{
    return (nSlot >= 1 && nSlot <= 4) || (nSlot >= 8 && nSlot <= 9);
}
__forceinline int INVENTORY_FindComponentArrayIndex(unsigned int dwCode, unsigned int dwAltCode, unsigned char nVersion)
{
    sub_0000000140288CB0(nVersion);
    for (unsigned int i = 1; i < 255; ++i)
    {
        if (g_0000000141EDB250[i].dwCode == dwAltCode || g_0000000141EDB250[i].dwCode == dwCode)
            return i;
    }
    return 0;
}
__forceinline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        ItemExtra* const pExtra = &pItem->pItemData->tExtra;
        return pExtra ? pExtra->pNextItem : nullptr;
    }
    return nullptr;
}

// Works out the components and colours of a character's look from what he wears.
// 0x0000000140289750
void sub_0000000140289750(D2UnitStrc* pUnit, unsigned char* pComponents, unsigned char* pColors)
{
    Inventory* const pInventory = static_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit*>(pUnit)));
    if (!pInventory || pInventory->signature != 0x1020304)
        return;

    for (D2UnitStrc* pItem = pInventory->pFirstItem; pItem; pItem = INVENTORY_GetNextItem(pItem))
    {
        if (pItem->dwUnitType != 4 || pItem->dwAnimMode != 1)
            continue;
        const int nItemId = pItem->dwClassId;
        Record_14025BCE0* const pRecord = DATATBLS_GetItemsTxtRecord(UNITS_GetVersion(pUnit), nItemId);
        D2_ASSERT(pRecord);
        const unsigned char nPage = ITEMS_GetBodyLocation(pItem);
        if (nPage != 1 && nPage != 4 && nPage != 5)
        {
            if (nPage == 3)
            {
                AppearanceSix tAppearance;
                INVENTORY_GetArmorComponents(pItem, &tAppearance);
                for (unsigned int i = 0; i < 16; ++i)
                {
                    if (!COMPOSIT_IsArmorComponent(i))
                        continue;
                    ArmTypeRecord* const pArmType = DATATBLS_GetArmTypeTxtRecord(pUnit->nVersion, sub_00000001402D74D0(i, reinterpret_cast<const unsigned char*>(&tAppearance)));
                    if (pItem->dwClassId > 0)
                    {
                        const int nCode = INVENTORY_FindComponentArrayIndex(pArmType->dwToken, pArmType->dwToken, pUnit->nVersion);
                        if (nCode)
                        {
                            pComponents[i] = (unsigned char)nCode;
                            if (!sub_00000001402742C0(pUnit, pItem, &pColors[i], 0))
                                pColors[i] = 0xFF;
                            else
                                ++pColors[i];
                            continue;
                        }
                    }
                    pComponents[i] = 0xFF;
                    pColors[i] = 0xFF;
                }
            }
        }
        else
        {
            if (!ITEMS_CheckType(UNITS_GetVersion(pUnit), pRecord->wType, 0x4C))
                sub_0000000140289460(pUnit, pComponents, pColors, pItem);
        }
    }
}
