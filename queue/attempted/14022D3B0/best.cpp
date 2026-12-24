// Which hands an item may go to for a player class: 1 for one hand, 2 for both hands, 3 for a class that throws with both.
#include "D2Assert.h"

struct D2ItemDataStrc
{
    char pad00[0x18];
    int dwItemFlags;                            // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char pad008[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x010
    char pad018[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_140214DE0
{
    char pad000[0x12B];
    unsigned char b2handed;                 // 0x12B
    char pad12C[0x14D - 0x12C];
    unsigned char b14D;                     // 0x14D
};
struct Record_14006E750
{
    char pad00[0xD2];
    unsigned char bD2;                      // 0xD2
};

Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int IsA(D2UnitStrc* pItem, int nType);   // 0x000000014022CD00
// iblis: differs the same object, seen through the types this unit names
Record_14006E750* sub_000000014006E750(unsigned char nVersion, int nClass);   // 0x000000014006E750

inline int ITEMS_CheckFlag(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & 0x80000000;
    return 0;
}
inline Record_140214DE0* ITEMS_GetRecord(D2UnitStrc* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(!pItem ? (unsigned char)0 : pItem->nVersion, !pItem ? 0xFFFFFFFF : pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord;
}
inline int ITEMS_Is2Handed(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    return ITEMS_GetRecord(pItem)->b2handed;
}

// 0x000000014022D3B0
int sub_000000014022D3B0(D2UnitStrc* pUnit, D2UnitStrc* pItem, bool bOneHand)
{
    if (pUnit && pUnit->dwUnitType == 0)
    {
        const int nClass = pUnit->dwClassId;
        if (nClass == 4 || ITEMS_CheckFlag(pItem))
        {
            if (ITEMS_GetRecord(pItem)->b14D)
                return 3;
        }
        if (nClass == 7 && ITEMS_Is2Handed(pItem) && IsA(pItem, 0x2E))
        {
            Record_14006E750* pRecord = sub_000000014006E750(pUnit->nVersion, nClass);
            if (pRecord)
            {
                if (!bOneHand && !pRecord->bD2)
                    return 2;
                return 1;
            }
            return !bOneHand + 1;
        }
    }
    return (ITEMS_Is2Handed(pItem) != 0) + 1;
}
