#include "D2Assert.h"

struct D2ItemDataStrc
{
    char p00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char p018[0x28];
    void* pAnimSeq;                         // 0x040
    char p048[0x10];
    int n58;                                // 0x058
    char p05C[0x8C];
    int nOwnerType;                         // 0x0E8
    int nOwnerId;                           // 0x0EC
    char p0F0[0x38];
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_14025BCE0
{
    char p000[0x124];
    unsigned char nBodyLoc;                 // 0x124
};
struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct Grid
{
    char p00[0x18];
    D2UnitStrc** slots;                     // 0x18
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
struct Info;
struct Unit2D69D0;
struct Unit;

int sub_000000014029D900(D2UnitStrc* pUnit, int nStateMask);   // 0x000000014029D900
D2UnitStrc* sub_000000014006E4F0(int nUnitId, int nUnitType);   // 0x000000014006E4F0
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
void sub_0000000140293F90(Unit2D69D0*, int*, int*, int*);   // 0x0000000140293F90
int sub_00000001402D6AE0(Unit*, unsigned int, unsigned int, int, void*, int*, unsigned char);   // 0x00000001402D6AE0
Grid* INVENTORY_GetGrid(Inventory* pInventory, size_t nIndex, const Info* pInfo);   // 0x0000000140285100
D2UnitStrc* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
D2UnitStrc* INVENTORY_GetCompositItem(Inventory* pInventory, unsigned char nComponent);   // 0x0000000140286D50
unsigned short sub_0000000140273EC0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140273EC0
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
unsigned int sub_0000000140112B70(D2UnitStrc* pUnit, unsigned char nComponent);   // 0x0000000140112B70

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

inline int ITEMS_CanBeEquipped(D2UnitStrc* pItem)
{
    if (!pItem)
        return 0;
    return !ITEMS_CheckItemFlag(pItem, 0x100) && !ITEMS_CheckItemFlag(pItem, 0x4000);
}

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
        return sub_000000014006E4F0(nId, nType);
    return sub_000000014006DD30(nId, nType);
}

inline int UNITS_GetAnimOrSeqMode(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType <= 1 && pUnit->pAnimSeq)
        return pUnit->n58;
    return pUnit->mode;
}

__forceinline int COMPOSIT_GetWeaponClassId(D2UnitStrc* pUnit, Inventory* pInventory, int* pWeaponClassId, unsigned int& nUnitType)
{
    if (!pUnit)
        return 0x68746820;
    nUnitType = pUnit->dwUnitType;
    unsigned int nClassId = pUnit->dwClassId;
    int& nMode = *pWeaponClassId;
    if (nUnitType <= 1 && pUnit->pAnimSeq)
        nMode = pUnit->n58;
    else
        nMode = pUnit->mode;
    if (pUnit->secondaryFlags & 8)
        sub_0000000140293F90(reinterpret_cast<Unit2D69D0*>(pUnit), reinterpret_cast<int*>(&nUnitType), reinterpret_cast<int*>(&nClassId), &nMode);
    return sub_00000001402D6AE0(reinterpret_cast<Unit*>(pUnit), nUnitType, nClassId, nMode, pInventory, pWeaponClassId, pUnit->tableIndex);
}

__forceinline unsigned short ITEMS_GetTypeFromCode(D2UnitStrc* pItem) { return sub_0000000140273EC0(pItem->tableIndex, pItem->dwClassId); }
__forceinline unsigned char ITEMS_GetComponent(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    Record_14025BCE0* const pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->nBodyLoc;
}
// The body-location item that supplies a graphics component: INVENTORY_GetCompositItem (0x140286D50), inlined for one hand.
__forceinline D2UnitStrc* INVENTORY_GetCompositItemInline(Inventory* pInventory, unsigned char nComponent)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;

    D2UnitStrc* pWeapon = sub_0000000140286B70(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        D2UnitStrc* pItem = pGrid->slots[i];
        if (pItem)
        {
            const int nWeaponClass = ITEMS_GetTypeFromCode(pItem);
            if (nWeaponClass == 2 || nWeaponClass == 3 || nWeaponClass == 12)
            {
                if (nComponent == 6)
                {
                    if (pItem != pWeapon)
                        return pItem;
                }
                else if (nComponent == 5 && pItem == pWeapon)
                {
                    return pItem;
                }
            }
            else
            {
                if (ITEMS_GetComponent(pItem) == nComponent)
                    return pItem;
            }
        }
    }
    return nullptr;
}
__forceinline Inventory* COMPOSIT_GetInventory(D2UnitStrc* pUnit)
{
    if (STATES_IsUnitShapeShifted(pUnit))
    {
        D2UnitStrc* pOwner;
        if (sub_000000014029D900(pUnit, 0x26) && (pUnit->secondaryFlags & 0x400) && (pOwner = CUNIT_GetOwnerUnit(pUnit)) != nullptr)
            return (Inventory*)sub_000000014027D6D0(pOwner);
        return (Inventory*)sub_000000014027D6D0(pUnit);
    }
    return (Inventory*)sub_000000014027D6D0(pUnit);
}

inline D2UnitStrc* COMPOSIT_GetSourceUnit(D2UnitStrc* pUnit)
{
    if (STATES_IsUnitShapeShifted(pUnit) && sub_000000014029D900(pUnit, 0x26) && (pUnit->secondaryFlags & 0x400))
    {
        D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pUnit);
        if (pOwner)
            return pOwner;
    }
    return pUnit;
}

__forceinline int IsCrossbow(D2UnitStrc* pUnit, unsigned int& nUnitType)
{
    Inventory* pInventory = COMPOSIT_GetInventory(pUnit);
    int nMode;
    return COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nMode, nUnitType) == 0x20776278;
}

// 0x000000014051CF50
D2UnitStrc* sub_000000014051CF50(void* pUnused, D2UnitStrc* pUnit, unsigned char nComponent)
{
    // non-original: the unread first argument's home slot holds the unit type, as in the original's frame.
    unsigned int& nUnitType = *reinterpret_cast<unsigned int*>(&pUnused);
    D2UnitStrc* pResult = nullptr;
    if (((nComponent == 5 || nComponent == 6) && IsCrossbow(pUnit, nUnitType)) || !sub_0000000140112B70(pUnit, nComponent))
    {
        Inventory* pInventory = (Inventory*)sub_000000014027D6D0(COMPOSIT_GetSourceUnit(pUnit));
        if (pInventory)
        {
            D2UnitStrc* pFirst = INVENTORY_GetCompositItem(pInventory, nComponent);
            D2UnitStrc* pItem = pFirst;
            if (!ITEMS_CanBeEquipped(pFirst) && nComponent == 6)
                pItem = INVENTORY_GetCompositItemInline(pInventory, 10);
            if (ITEMS_CanBeEquipped(pItem))
                pResult = pItem;
        }
    }
    return pResult;
}
