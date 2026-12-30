// iblis: std:c++17
#include "D2Assert.h"

struct D2InventoryStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x1BD - 0x08];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_140214DE0
{
    char unk0x000[0x12B];
    unsigned char n2Handed;                 // 0x12B
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nId);   // 0x0000000140214DE0
int ITEMS_AreStackablesEqual(D2UnitStrc* pItem1, D2UnitStrc* pItem2);   // 0x000000014022E4E0
int sub_0000000140242B60(D2UnitStrc* pPlayer, D2UnitStrc* pItem, D2UnitStrc* pTarget, int nBodyLoc);   // 0x0000000140242B60
// iblis: differs the same units under the type this function uses
int sub_0000000140240870(D2UnitStrc* pPlayer, D2UnitStrc* pItem, D2UnitStrc* pOther, D2UnitStrc* pTarget, int* pX, int* pY);   // 0x0000000140240870
// iblis: differs the places are signed here, as 0x000000014023F460 gives them
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x00000001402385C0
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the inventory of the unit under the type this function uses
int sub_000000014023F460(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nInvRecord, int* pX, int* pY, unsigned char nPage);   // 0x000000014023F460
// iblis: differs the types of its own source

__forceinline int UNITS_GetType(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
__forceinline int ITEMS_IsTwoHanded(D2UnitStrc* pItem)
{
    if (!pItem || UNITS_GetType(pItem) != 4)
        return 0;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->n2Handed;
}
__forceinline int INVENTORY_HasRoom(D2UnitStrc* pPlayer, D2UnitStrc* pItem, D2UnitStrc* pOther, D2UnitStrc* pTarget, int nInvRecord, int bBoth, int& nX, int& nY)
{
    if (!pTarget || !pItem)
        return 0;
    if (bBoth)
    {
        if (!sub_0000000140240870(pPlayer, pItem, pOther, pTarget, &nX, &nY))
            return 0;
    }
    else
    {
        D2InventoryStrc* pInventory = sub_0000000140236970(pPlayer);
        if (!sub_000000014023F460(pInventory, pTarget, nInvRecord, &nX, &nY, 0))
            return 0;
    }
    return 1;
}

// Says what a click on a body location does with the item on the cursor and the ones worn there: 1 can't be worn, 2 put on,
// 3 and 4 take off, 5 and 7 swap, 6 stack, 0 nothing.
// The third and the seventh parameter come in unused; the places looked for are written over them.
// 0x0000000140242D60
int sub_0000000140242D60(D2UnitStrc* pPlayer, int nBodyLoc, int nPlaceY, D2UnitStrc* pItem, D2UnitStrc* pOther, D2UnitStrc* pTarget, int nPlaceX, int bBoth)
{
    if (pItem)
    {
        if (pOther)
        {
            if (ITEMS_AreStackablesEqual(pOther, pItem))
                return 6;
            if (sub_0000000140242B60(pPlayer, pItem, pTarget, nBodyLoc))
            {
                if (!bBoth || sub_0000000140240870(pPlayer, pItem, pOther, nullptr, &nPlaceY, nullptr))
                    return 5;
                return 0;
            }
            if (INVENTORY_HasRoom(pPlayer, pItem, pOther, pTarget, sub_00000001402385C0(pPlayer, 0, 1), bBoth, nPlaceX, nPlaceY))
                return 7;
            return 0;
        }
        if (pTarget)
        {
            if (sub_0000000140242B60(pPlayer, pItem, pTarget, nBodyLoc))
                return 1;
            if (!bBoth || sub_0000000140240870(pPlayer, pItem, pTarget, nullptr, &nPlaceY, nullptr))
                return 2;
            return 0;
        }
        return 1;
    }
    if (pOther)
        return 3;
    if (pTarget && ITEMS_IsTwoHanded(pTarget))
        return 4;
    return 0;
}
