// D2GAME_ITEMS_UpdateTransferredProperties
// After Iblis-Codex's D2GAME_ITEMS_UpdateTransferredProperties (1.14d 0x0055C730, Source/D2Game/ITEMS/ItemMode.cpp).
// D2R first reads the item's timed events into the item before it deletes them.
#include "D2Assert.h"

struct D2GameStrc;
struct D2InventoryStrc;

struct D2UnitEventStrc
{
    unsigned char nTimerType;               // 0x00
    char unk0x01[3];
    int nFrame;                             // 0x04
    char unk0x08[0x18 - 0x08];
    unsigned int dwUnitId;                  // 0x18
    char unk0x1C[0x20 - 0x1C];
    int nValue;                             // 0x20
    char unk0x24[0x38 - 0x24];
    D2UnitEventStrc* pNext;                 // 0x38
};

struct D2UnitStrc;

struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0x78 - 0x20];
    D2StatListStrc* pParent;                // 0x078
    char unk0x080[0xE0 - 0x80];
    D2UnitStrc* pOwner;                     // 0x0E0
    char unk0x0E8[0xB30 - 0xE8];
    unsigned int StatFlags[1];              // 0xB30
};

struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    char unk0x04[0x18 - 0x04];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x3C - 0x1C];
    int nEventFrame;                        // 0x3C
    char unk0x40[0x55 - 0x40];
    unsigned char nInvPage;                 // 0x55
    char unk0x56[0xA0 - 0x56];
    D2InventoryStrc* pOwnerInventory;       // 0xA0
    char unk0xA8[0xB9 - 0xA8];
    unsigned char nBodyLoc;                 // 0xB9
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x88 - 0x18];
    D2StatListStrc* pStatList;              // 0x088
    char unk0x090[0x128 - 0x90];
    unsigned int secondaryFlags;            // 0x128
    int nEventValue;                        // 0x12C
    char unk0x130[0x148 - 0x130];
    D2UnitEventStrc* pEvent;                // 0x148
    char unk0x150[0x1BD - 0x150];
    unsigned char nVersion;                 // 0x1BD
};

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Record_14006CAE0
{
    char unk0x00[0x3F];
    unsigned char nFlags;                   // 0x3F
};

struct Record_1402B5C00
{
    char unk0x00[0x0C];
    int nValue;                             // 0x0C
};

Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_MergeStatLists(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType);   // 0x0000000140254D30
void sub_0000000140255EB0(D2UnitStrc* pUnit);   // 0x0000000140255EB0
int IsA(void* pItem, int nType);   // 0x0000000140273980
unsigned int sub_0000000140275840(D2UnitStrc* pPlayer, D2UnitStrc* pSetItem, int bCountThisItem);   // 0x0000000140275840
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int sub_0000000140284320(D2UnitStrc* pUnit);   // 0x0000000140284320
D2UnitStrc* sub_0000000140286B70(D2InventoryStrc* pInventory);   // 0x0000000140286B70
Record_1402B5C00* sub_00000001402B5C00(unsigned char nVersion, int bHigh, int nId);   // 0x00000001402B5C00
int ITEMS_SetBonusStatList(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nUpdateMode);   // 0x00000001402D4690
void sub_0000000140318140(unsigned char nTableIndex, D2UnitStrc* pUnit, void* pData, int nMode);   // 0x0000000140318140
void sub_0000000140335020(D2GameStrc* pGame, D2UnitEventStrc* pEvent);   // 0x0000000140335020

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    const unsigned char nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nState < g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount)
    {
        D2StatListStrc* pStatList = pUnit->pStatList;
        if (pStatList && pStatList->dwFlags < 0)
            return (pStatList->StatFlags[nState >> 5] & (1 << (nState & 31))) != 0;
    }
    return 0;
}

__forceinline D2UnitStrc* STATLIST_GetOwner(D2UnitStrc* pUnit)
{
    if (!pUnit->pStatList)
        return nullptr;
    D2StatListStrc* pParent = pUnit->pStatList->pParent;
    if (!pParent || pParent->dwFlags >= 0)
        return nullptr;
    return pParent->pOwner;
}

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
        return pItem->pItemData;
    return nullptr;
}

inline unsigned int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem))
        return pItemData->dwItemFlags & dwFlag;
    return 0;
}

inline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nTimerType, unsigned int dwUnitId)
{
    D2UnitEventStrc* pEvent = pUnit->pEvent;
    while (pEvent)
    {
        D2UnitEventStrc* pNext = pEvent->pNext;
        if (pEvent->nTimerType == nTimerType && (!dwUnitId || pEvent->dwUnitId == dwUnitId))
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}

// 0x0000000140318EA0
void D2GAME_ITEMS_UpdateTransferredProperties(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pTarget, int bUpdateStatList, int bUpdateVitals)
{
    if (!pTarget || !pItem || pItem->dwUnitType != 4)
        return;

    if (pTarget->dwUnitType == 0 && STATES_CheckState(pTarget, 7))
        return;

    const unsigned int dwItemId = pItem->dwUnitId;
    if (pTarget->secondaryFlags >> 31)
    {
        int nFrame = 0;
        D2UnitEventStrc* pEvent = pTarget->pEvent;
        while (pEvent)
        {
            D2UnitEventStrc* pNext = pEvent->pNext;
            if (pEvent->nTimerType == 9 && pEvent->nFrame > 0 && (pEvent->nFrame < nFrame || !nFrame) && (!dwItemId || pEvent->dwUnitId == dwItemId))
                nFrame = pEvent->nFrame;
            pEvent = pNext;
        }
        pItem->pItemData->nEventFrame = nFrame;

        pEvent = pTarget->pEvent;
        while (pEvent)
        {
            D2UnitEventStrc* pNext = pEvent->pNext;
            if (pEvent->nTimerType == 9 && pEvent->nFrame > 0 && pEvent->dwUnitId == dwItemId)
            {
                pItem->nEventValue = pEvent->nValue;
                break;
            }
            pEvent = pNext;
        }
    }

    D2GAME_EVENTS_Delete(pGame, pTarget, 9, dwItemId);

    if (pTarget != STATLIST_GetOwner(pItem))
        return;

    D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
    if (pItemData && pItemData->dwQualityNo == 5)
    {
        if (D2InventoryStrc* pInventory = sub_000000014027D6D0(pTarget))
        {
            D2ItemDataStrc* pData = ITEMS_GetItemData(pItem);
            if (pData && &pData->pOwnerInventory && pInventory == pData->pOwnerInventory && pData->nBodyLoc == 3)
                sub_0000000140275840(pTarget, pItem, 1);
            ITEMS_SetBonusStatList(pTarget, pItem, 1);
        }
    }

    D2UnitStrc* pLeftWeapon = nullptr;
    int bHasWeapon = 0;
    switch (pTarget->dwUnitType)
    {
    case 0:
        bHasWeapon = 1;
        break;
    case 1:
    {
        Record_14006CAE0* pRecord = sub_000000014006CAE0(pTarget->nVersion, pTarget->dwClassId);
        if (pRecord && (pRecord->nFlags & 1))
        {
            bHasWeapon = 1;
        }
        else if (pTarget->dwUnitType == 1)
        {
            Record_1402B5C00* pHireling = sub_00000001402B5C00(pTarget->nVersion, pTarget->nVersion != 1, pTarget->dwClassId);
            if (pHireling && pHireling->nValue)
                bHasWeapon = 1;
        }
        break;
    }
    }
    if (bHasWeapon)
    {
        if (D2InventoryStrc* pInventory = sub_000000014027D6D0(pTarget))
            pLeftWeapon = sub_0000000140286B70(pInventory);
    }

    if (!ITEMS_CheckItemFlag(pItem, 0x100) || bUpdateStatList)
    {
        if (pItem->pStatList)
            sub_0000000140252850(pItem->nVersion, pItem->pStatList);
    }

    if (sub_0000000140284320(pTarget) && pLeftWeapon && IsA(pItem, 0x2D) && pLeftWeapon != pItem)
    {
        if (!ITEMS_CheckItemFlag(pLeftWeapon, 0x100) || bUpdateStatList)
        {
            if (STATLIST_GetOwner(pLeftWeapon))
                STATLIST_MergeStatLists(pTarget, pLeftWeapon, 1);
        }
    }

    const int nMode = pItem->mode;
    if (nMode == 2 || nMode == 0)
    {
        D2ItemDataStrc* pData = ITEMS_GetItemData(pItem);
        if (pData && !pData->nInvPage && pTarget->dwUnitType == 0)
            sub_0000000140318140(pTarget->nVersion, pTarget, pItem, 0);
    }

    if (bUpdateVitals)
        sub_0000000140255EB0(pTarget);
}
