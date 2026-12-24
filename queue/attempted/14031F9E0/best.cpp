// Whether a unit (a player or a mercenary) may wear an item.
#include "D2Assert.h"

struct D2ItemDataStrc
{
    char pad00[0x18];
    unsigned int dwFlags;                   // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char pad008[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x010
    char pad018[0x124 - 0x18];
    unsigned int dwFlags;                   // 0x124
    char pad128[0x1BD - 0x128];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_14025BCE0
{
    char pad000[0x12B];
    unsigned char b2handed;                 // 0x12B
    char pad12C[0x12E - 0x12C];
    short nType;                            // 0x12E
};
struct Record_14026DAD0
{
    char pad00[0x20];
    unsigned char nClass;                   // 0x20
};
struct Record_1402B5C00
{
    char pad00[0x0C];
    int n0C;                                // 0x0C
    char pad10[0x8C - 0x10];
    signed char nClass;                     // 0x8C
};
struct Record_14006CAE0
{
    char pad00[0x3F];
    unsigned char nFlags3F;                 // 0x3F
    char pad40[0x80 - 0x40];
    short nItemType1;                       // 0x80
    short nItemType2;                       // 0x82
};
struct Wearer_14031F9E0
{
    D2UnitStrc* pUnit;                      // 0x00
};

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
Record_14026DAD0* sub_000000014026DAD0(unsigned char nVersion, int nType);   // 0x000000014026DAD0
int sub_0000000140273E60(D2UnitStrc* pItem);   // 0x0000000140273E60
bool sub_0000000140273260(D2UnitStrc* pUnit, D2UnitStrc* pItem, int bFlag);   // 0x0000000140273260
Record_1402B5C00* sub_00000001402B5C00(unsigned char nVersion, int bExpansion, int nClassId);   // 0x00000001402B5C00
int sub_0000000140273980(D2UnitStrc* pItem, int nType);   // 0x0000000140273980
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nClassId);   // 0x000000014006CAE0

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwFlags & nFlag;
    return 0;
}
inline int ITEMS_GetItemType(D2UnitStrc* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(!pItem ? 0 : pItem->nVersion, !pItem ? 0xFFFFFFFF : pItem->dwClassId);
    int nType = -1;
    if (pRecord)
        nType = pRecord->nType;
    return nType;
}
inline int ITEMS_IsClassSpecific(D2UnitStrc* pItem)
{
    Record_14026DAD0* pRecord = sub_000000014026DAD0(pItem->nVersion, ITEMS_GetItemType(pItem));
    if (!pRecord)
        return 0;
    return pRecord->nClass < 8;
}
inline int UNITS_IsMonster(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->dwUnitType == 1;
}
inline int UNITS_IsMonsterI(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->dwUnitType == 1;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}
inline int ITEMS_Is2Handed(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->b2handed;
}
inline Record_1402B5C00* HIRELING_GetRecord(D2UnitStrc* pUnit)
{
    return sub_00000001402B5C00(pUnit->nVersion, pUnit->nVersion != 1, pUnit->dwClassId);
}
inline int HIRELING_GetAct(D2UnitStrc* pUnit)
{
    if (UNITS_IsMonster(pUnit))
    {
        Record_1402B5C00* pRecord = HIRELING_GetRecord(pUnit);
        if (pRecord)
            return pRecord->n0C;
    }
    return 0;
}
inline int HIRELING_GetClass(D2UnitStrc* pUnit)
{
    if (UNITS_IsMonster(pUnit) && (pUnit->dwFlags & 0x200))
    {
        Record_1402B5C00* pRecord = HIRELING_GetRecord(pUnit);
        if (pRecord && pRecord->nClass >= 0)
            return pRecord->nClass;
    }
    return 8;
}
inline bool HIRELING_IsItemClass(D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    const int nClass = HIRELING_GetClass(pUnit);
    return nClass == sub_0000000140273E60(pItem);
}
inline bool HIRELING_CheckClass(D2UnitStrc* pUnit, D2UnitStrc* pItem, bool bCheck)
{
    if (!bCheck)
        return true;
    return HIRELING_IsItemClass(pUnit, pItem);
}
inline Record_14006CAE0* MONSTERS_GetRecord(D2UnitStrc* pUnit)
{
    return sub_000000014006CAE0(!pUnit ? 0 : pUnit->nVersion, !pUnit ? 0xFFFFFFFF : pUnit->dwClassId);
}
inline int MONSTERS_CanUse2Handed(D2UnitStrc* pUnit)
{
    Record_14006CAE0* pRecord = MONSTERS_GetRecord(pUnit);
    if (!pRecord)
        return 0;
    return pRecord->nFlags3F & 0x20;
}
inline void MONSTERS_GetItemTypes(D2UnitStrc* pUnit, int* pType1, int* pType2)
{
    if (UNITS_IsMonster(pUnit))
    {
        Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, pUnit->dwClassId);
        if (pRecord)
        {
            *pType1 = pRecord->nItemType1;
            *pType2 = pRecord->nItemType2;
            return;
        }
    }
}

// 0x000000014031F9E0
bool sub_000000014031F9E0(Wearer_14031F9E0* pWearer, D2UnitStrc* pItem)
{
    int nType1 = -1;
    int nType2 = -1;
    if (!ITEMS_CheckItemFlag(pItem, 0x10))
        return false;
    const bool bClassItem = ITEMS_IsClassSpecific(pItem);
    if (bClassItem)
    {
        if (pWearer->pUnit && pWearer->pUnit->dwUnitType == 0)
        {
            const int nClass = pWearer->pUnit->dwClassId;
            if (nClass == sub_0000000140273E60(pItem))
                return true;
        }
        if (!UNITS_IsMonster(pWearer->pUnit))
            return false;
    }
    if (!UNITS_IsMonster(pWearer->pUnit))
        return true;
    if (ITEMS_CheckItemFlag(pItem, 0x100))
        return false;
    if (sub_0000000140273260(pWearer->pUnit, pItem, 0))
        return false;

    const int nAct = HIRELING_GetAct(pWearer->pUnit);
    const bool bClass = HIRELING_CheckClass(pWearer->pUnit, pItem, nAct && bClassItem);
    if (nAct && (sub_0000000140273980(pItem, 3) || sub_0000000140273980(pItem, 0x25)))
        return bClass;

    const bool bHands = !(ITEMS_Is2Handed(pItem) && MONSTERS_CanUse2Handed(pWearer->pUnit));
    MONSTERS_GetItemTypes(pWearer->pUnit, &nType1, &nType2);
    if (bClass && bHands)
    {
        if (nType1 != -1 && sub_0000000140273980(pItem, nType1))
            return true;
        if (nType2 != -1 && sub_0000000140273980(pItem, nType2))
            return true;
    }
    return false;
}
