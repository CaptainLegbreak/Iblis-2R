#include "D2Assert.h"

// GFXUTIL_GetBodyLocItemShift (1.14d 0x004DB570 in Source/D2Client/ENGINE/GfxUtil.cpp, body from Iblis-Codex), D2R
// form: the colour table of the item drawn for one composit component (an armour piece falls back to the torso's
// item), or pDefault.

struct D2ItemDataStrc
{
    char _unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char p008[0x8];
    D2ItemDataStrc* pItemData;              // 0x010
    char p018[0xD0];
    int nOwnerType;                         // 0x0E8
    int nOwnerId;                           // 0x0EC
    char p0F0[0x38];
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct D2ItemsTxt
{
    char p000[0x124];
    unsigned char nComponent;               // 0x124
};
struct Inventory_1400F5020
{
    unsigned int dwSignature;               // 0x00
};
struct Grid_1400F5020
{
    char p00[0x18];
    D2UnitStrc** ppSlots;                   // 0x18
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
struct Info;
struct Unit_1400C5DD0;

int sub_00000001400C5DD0(Unit_1400C5DD0* pUnit);   // 0x00000001400C5DD0
int sub_0000000140255BE0(D2UnitStrc* pUnit, int nStateMask);   // 0x0000000140255BE0
// iblis: differs the same object under the type name this unit uses; the caller tests the result as a flag
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline D2UnitStrc* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
// iblis: differs this caller uses the unit it returns (rax is tested and passed on)
Inventory_1400F5020* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* INVENTORY_GetCompositItem(Inventory_1400F5020* pInventory, unsigned char nComponent);   // 0x000000014023FD90
// iblis: differs the same objects under the type names this unit uses
Grid_1400F5020* INVENTORY_GetGrid(Inventory_1400F5020* pInventory, size_t nIndex, const Info* pInfo);   // 0x000000014023E110
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* sub_000000014023FBB0(Inventory_1400F5020* pInventory);   // 0x000000014023FBB0
// iblis: differs the same objects under the type names this unit uses
unsigned short sub_000000014022D2B0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014022D2B0
D2ItemsTxt* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
// iblis: differs the same record under the type name this unit uses
int sub_0000000140227630(D2UnitStrc* pItem);   // 0x0000000140227630
const unsigned char* sub_000000014022D660(D2UnitStrc* pUnit, D2UnitStrc* pItem, unsigned char* pShift, int nUnused);   // 0x000000014022D660

inline int STATES_IsUnitShapeShifted(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return (pUnit->secondaryFlags >> 3) & 1;
}

inline D2UnitStrc* CUNIT_GetOwnerUnit(D2UnitStrc* pUnit)
{
    const int nType = pUnit->nOwnerType;
    const int nId = pUnit->nOwnerId;
    if (nType == 3)
        return GetUnit_140067470(nId, nType);
    return GetUnit_140067470(nId, nType);
}

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem->pItemData)
        return pItem->pItemData->dwItemFlags & nFlag;
    return 0;
}


inline unsigned char ITEMS_GetComponent(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    D2ItemsTxt* pRecord = sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->nComponent;
}

// non-original: the link inlined INVENTORY_GetCompositItem (0x000000014023FD90) at the second call; its body.
inline D2UnitStrc* INVENTORY_GetCompositItemInline(Inventory_1400F5020* pInventory, unsigned char nComponent)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    Grid_1400F5020* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
    if (!pGrid)
        return nullptr;
    D2UnitStrc* pLeftHandItem = sub_000000014023FBB0(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        D2UnitStrc* pItem = pGrid->ppSlots[i];
        if (pItem)
        {
            const int nWeaponClass = sub_000000014022D2B0(pItem->tableIndex, pItem->dwClassId);
            if (nWeaponClass == 2 || nWeaponClass == 3 || nWeaponClass == 12)
            {
                if (nComponent == 6)
                {
                    if (pItem != pLeftHandItem)
                        return pItem;
                }
                else if (nComponent == 5 && pItem == pLeftHandItem)
                {
                    return pItem;
                }
            }
            else if (ITEMS_GetComponent(pItem) == nComponent)
            {
                return pItem;
            }
        }
    }
    return nullptr;
}

inline int COMPOSIT_IsArmorComponent(unsigned char nComponent)
{
    return nComponent == 2 || nComponent == 3 || nComponent == 4 || nComponent == 8 || nComponent == 9;
}

// 0x00000001400F5020
const unsigned char* sub_00000001400F5020(D2UnitStrc* pUnit, unsigned char nBodyLoc, const unsigned char* pDefault)
{
    if (nBodyLoc >= 16)
        return pDefault;

    if (pUnit && !sub_00000001400C5DD0(reinterpret_cast<Unit_1400C5DD0*>(pUnit)))
    {
        D2UnitStrc* pOwner;
        Inventory_1400F5020* pInventory = sub_0000000140236970((STATES_IsUnitShapeShifted(pUnit) && sub_0000000140255BE0(pUnit, 0x26) && (pUnit->secondaryFlags & 0x400) && (pOwner = CUNIT_GetOwnerUnit(pUnit)) != nullptr) ? pOwner : pUnit);

        if (pInventory)
        {
            D2UnitStrc* pItem = INVENTORY_GetCompositItem(pInventory, nBodyLoc);
            if (!pItem && nBodyLoc != 1 && COMPOSIT_IsArmorComponent(nBodyLoc))
                pItem = INVENTORY_GetCompositItemInline(pInventory, 1);

            if (pItem && !ITEMS_CheckItemFlag(pItem, 0x100) && !ITEMS_CheckItemFlag(pItem, 0x4000))
            {
                if (sub_0000000140227630(pItem) == 0x2074696C)
                    return nullptr;

                unsigned char nShift;
                const unsigned char* pResult = sub_000000014022D660(pUnit, pItem, &nShift, 0);
                if (pResult)
                    return pResult;
            }
        }
    }

    return pDefault;
}
