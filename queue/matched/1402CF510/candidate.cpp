#include "D2Assert.h"

struct D2UnitStrc;
struct D2DataTablesStrc
{
    char unk000[0x298];
    int nStatesTxtRecordCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record_140214DE0
{
    char unk000[0xF8];
    int dwGemOffset;                        // 0xF8
    char unk0FC[0x52];
    unsigned char nGemApplyType;            // 0x14E
};
struct Record_14021A4E0;
struct Record_1400670E0
{
    char unk00[0x3F];
    unsigned char nFlags3F;                 // 0x3F
};
struct Record_14026DE80
{
    char unk00[0x0C];
    int enabled;                            // 0x0C
};
struct D2PropertyStrc
{
    short nProperty;                        // 0x00
    short nPropertyHigh;                    // 0x02
    int nLayer;                             // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};
struct D2InventoryStrc;
struct D2ItemExtraDataStrc
{
    D2InventoryStrc* pParentInv;            // 0x00
    char unk08[0x11];
    unsigned char nNodePos;                 // 0x19
};
struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    char unk04[0x14];
    unsigned int dwItemFlags;               // 0x18
    char unk1C[0x39];
    unsigned char nInvPage;                 // 0x55
    char unk56[0x4A];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};
struct D2StatListExStrc
{
    char unk000[0x1C];
    int dwFlags;                            // 0x01C
    char unk020[0xAD0];
    unsigned short aStateFlags[2];          // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk018[0x20];
    void* pDynamicPath;                     // 0x038
    char unk040[0x48];
    D2StatListExStrc* stats;          // 0x088
    char unk090[0x12D];
    unsigned char nVersion;                 // 0x1BD
};
int IsA(D2UnitStrc* pItem, int nItemType);   // 0x000000014022CD00
// iblis: differs the same object, seen through the types this unit names
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
Record_14021A4E0* sub_000000014021A4E0(unsigned char nVersion, int nIndex);   // 0x000000014021A4E0
const D2PropertyStrc* sub_00000001402838E0(const void* pMods, int nMod, int nPropSet);   // 0x00000001402838E0
// Argument 7 of 0x140286440 is never read, so the link dropped it, and what the original passed is not known: the nullptr stands for it.
void sub_0000000140286440(unsigned char nVersion, int nMode, D2UnitStrc* pUnit, D2UnitStrc* pItem, const void* pMods, int nMod, int nPropSet, void* pUnused, const D2PropertyStrc* pProperty, int nState, int nFlag, D2UnitStrc* pTargetUnit);   // 0x0000000140286440
// iblis: differs the same object, seen through the types this unit names
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
Record_14026DE80* sub_000000014026DE80(unsigned char nVersion, int bHigh, int nId);   // 0x000000014026DE80
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_000000014023FBB0(D2InventoryStrc* pInventory);   // 0x000000014023FBB0
// iblis: differs the same object, seen through the types this unit names
int sub_000000014023D330(D2UnitStrc* pUnit);   // 0x000000014023D330
// iblis: differs the same object, seen through the types this unit names
unsigned int sub_000000014022EB70(D2UnitStrc* pUnit, D2UnitStrc* pItem, int bMask);   // 0x000000014022EB70
void sub_000000014028AB90(D2UnitStrc* pItem, unsigned int nMask);   // 0x000000014028AB90
int ITEMS_SetBonusStatList(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nState);   // 0x000000014028AE50
// iblis: differs the same object, seen through the types this unit names
void STATLIST_MergeStatLists(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType);   // 0x000000014020EEF0
void Animation(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140238EB0

__forceinline unsigned char ITEMS_GetGemApplyType(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 4);
    Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(pUnit->nVersion, pUnit->dwClassId);
    D2_ASSERT(pItemsTxtRecord);
    return pItemsTxtRecord->nGemApplyType;
}
__forceinline void ITEMMODS_AssignProperty(int nType, D2UnitStrc* pTargetUnit, D2UnitStrc* pItem, const void* pMods, int nPropSet)
{
    const unsigned char nVersion = pItem ? pItem->nVersion : 0;
    for (int nMod = 0; nMod < 3; ++nMod)
    {
        const D2PropertyStrc* pProperty = sub_00000001402838E0(pMods, nMod, nPropSet);
        if (!pProperty || pProperty->nProperty < 0)
            break;
        sub_0000000140286440(nVersion, nType, nullptr, pItem, pMods, nMod, nPropSet, nullptr, pProperty, 0, 0x40, pTargetUnit);
    }
}
__forceinline D2ItemExtraDataStrc* ITEMS_GetExtraData(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return nullptr;
    if (!pItem->pItemData)
        return nullptr;
    return &pItem->pItemData->tExtraData;
}
__forceinline unsigned int ITEMS_GetSetMask(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2InventoryStrc* pInventory)
{
    D2ItemExtraDataStrc* pExtraData = ITEMS_GetExtraData(pItem);
    if (pExtraData && pInventory == pExtraData->pParentInv && pItem->pItemData->tExtraData.nNodePos == 3)
        return sub_000000014022EB70(pUnit, pItem, 1);
    return 0;
}
// 0x14028B0E0, inlined here
__forceinline int ITEMS_UpdateSets(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nState, int bForce)
{
    if (!pUnit || !pItem || pItem->dwUnitType != 4)
        return 0;
    D2InventoryStrc* pInventory = sub_0000000140236970(pUnit);
    if (!pInventory)
        return 0;
    const unsigned int nMask = ITEMS_GetSetMask(pUnit, pItem, pInventory);
    if (bForce || !nState)
        sub_000000014028AB90(pItem, nMask);
    ITEMS_SetBonusStatList(pUnit, pItem, nState);
    return 1;
}
__forceinline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    if (!pItem->pItemData)
        return 0;
    return pItem->pItemData->dwItemFlags & nFlag;
}
__forceinline bool MONSTERS_IsHireling(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        Record_14026DE80* pRecord = sub_000000014026DE80(pUnit->nVersion, pUnit->nVersion != 1, pUnit->dwClassId);
        if (pRecord && pRecord->enabled)
            return true;
    }
    return false;
}
__forceinline bool MONSTERS_CanHaveInventory(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return false;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nVersion, pUnit->dwClassId);
    if (pRecord && (pRecord->nFlags3F & 1))
        return true;
    return MONSTERS_IsHireling(pUnit);
}
__forceinline void UNITS_UpdateAnimRateAndVelocity(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    if (pUnit->pDynamicPath)
        Animation(pUnit, "", 0);
}
void sub_00000001402CF1A0(unsigned char nVersion, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nMode);   // 0x00000001402CF1A0
// iblis: differs the same object, seen through the types this unit names

__forceinline bool STATES_IsPlayerBody(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    const unsigned char nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount > 7 && pUnit->stats && pUnit->stats->dwFlags < 0 && (pUnit->stats->aStateFlags[0] & 0x80);
}
__forceinline int ITEMS_GetItemQuality(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
        return 2;
    return pItem->pItemData->dwQualityNo;
}
__forceinline int ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
        return 0xFF;
    return pItem->pItemData->nInvPage;
}
// 0x1402CF490, inlined here
__forceinline void ITEMMODE_AddItemScrollSkillQuantity(D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pItem);
    if (pUnit->dwUnitType == 0)
        sub_00000001402CF1A0(pUnit->nVersion, pUnit, pItem, 1);
}

__forceinline bool ITEMS_CanMerge(D2UnitStrc* pItem, int bAllow)
{
    return !ITEMS_CheckItemFlag(pItem, 0x100) || bAllow;
}
// Puts an item's stats on the unit that wears it, or a gem's or rune's on the item it sits in.
// 0x00000001402CF510
void sITEMSAddStatsList(unsigned char nVersion, D2UnitStrc* pItem, D2UnitStrc* pUnit, int bAllowBrokenItemStats)
{
    if (!pUnit || !pItem || pItem->dwUnitType != 4)
        return;
    const int nUnitType = pUnit ? pUnit->dwUnitType : 6;
    if (nUnitType == 0 && STATES_IsPlayerBody(pUnit))
        return;

    if (IsA(pItem, 0x14))
    {
        if (pUnit->dwUnitType != 4)
            return;
        Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(nVersion, pItem->dwClassId);
        if (!pItemsTxtRecord)
            return;
        Record_14021A4E0* pGemsTxtRecord = sub_000000014021A4E0(nVersion, pItemsTxtRecord->dwGemOffset);
        if (!pGemsTxtRecord)
            return;
        ITEMMODS_AssignProperty(2, nullptr, pItem, pGemsTxtRecord, ITEMS_GetGemApplyType(pUnit));
    }
    else if (IsA(pItem, 0x4B))
    {
        if (pUnit->dwUnitType != 4)
            return;
        Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(nVersion, pItem->dwClassId);
        if (!pItemsTxtRecord)
            return;
        Record_14021A4E0* pGemsTxtRecord = sub_000000014021A4E0(nVersion, pItemsTxtRecord->dwGemOffset);
        if (!pGemsTxtRecord)
            return;
        ITEMMODS_AssignProperty(5, pUnit, pItem, pGemsTxtRecord, ITEMS_GetGemApplyType(pUnit));
    }
    else if (ITEMS_GetItemQuality(pItem) == 5)
    {
        ITEMS_UpdateSets(pUnit, pItem, 0, 0);
    }

    if (pItem->mode == 2 || (pItem->mode == 0 && ITEMS_GetInvPage(pItem) == 0))
        ITEMMODE_AddItemScrollSkillQuantity(pUnit, pItem);

    D2UnitStrc* pLeftHandWeapon = nullptr;
    if (pUnit->dwUnitType == 0 || MONSTERS_CanHaveInventory(pUnit))
    {
        D2InventoryStrc* pInventory = sub_0000000140236970(pUnit);
        if (pInventory)
            pLeftHandWeapon = sub_000000014023FBB0(pInventory);
    }

    int bType = 1;
    if (sub_000000014023D330(pUnit))
    {
        if (pItem != pLeftHandWeapon && IsA(pItem, 0x2D))
            bType = 0;
        if (!ITEMS_CanMerge(pItem, bAllowBrokenItemStats))
            goto SkipMerge;
    }
    else
    {
        if (ITEMS_CheckItemFlag(pItem, 0x100) && !bAllowBrokenItemStats)
            goto SkipMerge;
    }
    STATLIST_MergeStatLists(pUnit, pItem, bType);
SkipMerge:
    UNITS_UpdateAnimRateAndVelocity(pUnit);
}
