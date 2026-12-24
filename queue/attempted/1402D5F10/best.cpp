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
struct Record_140214DE0
{
    char pad000[0x12B];
    unsigned char b2handed;                 // 0x12B
    char pad12C[0x12E - 0x12C];
    short nType;                            // 0x12E
};
struct Record_140226B90
{
    char pad00[0x20];
    unsigned char nClass;                   // 0x20
};
struct Record_14026DE80
{
    char pad00[0x0C];
    int n0C;                                // 0x0C
    char pad10[0x8C - 0x10];
    signed char nClass;                     // 0x8C
};
struct Record_1400670E0
{
    char pad00[0x3F];
    unsigned char nFlags3F;                 // 0x3F
    char pad40[0x80 - 0x40];
    short nItemType1;                       // 0x80
    short nItemType2;                       // 0x82
};
struct Wearer_1402D5F10
{
    D2UnitStrc* pUnit;                      // 0x00
};

Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
Record_140226B90* sub_0000000140226B90(unsigned char nVersion, int nType);   // 0x0000000140226B90
int sub_000000014022D230(D2UnitStrc* pItem);   // 0x000000014022D230
bool sub_000000014022C5D0(D2UnitStrc* pUnit, D2UnitStrc* pItem, int bFlag);   // 0x000000014022C5D0
Record_14026DE80* sub_000000014026DE80(unsigned char nVersion, int bExpansion, int nClassId);   // 0x000000014026DE80
int sub_000000014022CD00(D2UnitStrc* pItem, int nType);   // 0x000000014022CD00
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nClassId);   // 0x00000001400670E0

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwFlags & nFlag;
    return 0;
}
inline int ITEMS_GetItemType(D2UnitStrc* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(!pItem ? 0 : pItem->nVersion, !pItem ? 0xFFFFFFFF : pItem->dwClassId);
    int nType = -1;
    if (pRecord)
        nType = pRecord->nType;
    return nType;
}
inline int ITEMS_IsClassSpecific(D2UnitStrc* pItem)
{
    Record_140226B90* pRecord = sub_0000000140226B90(pItem->nVersion, ITEMS_GetItemType(pItem));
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
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->b2handed;
}
inline Record_14026DE80* HIRELING_GetRecord(D2UnitStrc* pUnit)
{
    return sub_000000014026DE80(pUnit->nVersion, pUnit->nVersion != 1, pUnit->dwClassId);
}
inline int HIRELING_GetAct(D2UnitStrc* pUnit)
{
    if (UNITS_IsMonster(pUnit))
    {
        Record_14026DE80* pRecord = HIRELING_GetRecord(pUnit);
        if (pRecord)
            return pRecord->n0C;
    }
    return 0;
}
inline int HIRELING_GetClass(D2UnitStrc* pUnit)
{
    if (UNITS_IsMonster(pUnit) && (pUnit->dwFlags & 0x200))
    {
        Record_14026DE80* pRecord = HIRELING_GetRecord(pUnit);
        if (pRecord && pRecord->nClass >= 0)
            return pRecord->nClass;
    }
    return 8;
}
inline bool HIRELING_IsItemClass(D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    const int nClass = HIRELING_GetClass(pUnit);
    return nClass == sub_000000014022D230(pItem);
}
inline bool HIRELING_CheckClass(D2UnitStrc* pUnit, D2UnitStrc* pItem, bool bCheck)
{
    if (!bCheck)
        return true;
    return HIRELING_IsItemClass(pUnit, pItem);
}
inline Record_1400670E0* MONSTERS_GetRecord(D2UnitStrc* pUnit)
{
    return sub_00000001400670E0(!pUnit ? 0 : pUnit->nVersion, !pUnit ? 0xFFFFFFFF : pUnit->dwClassId);
}
inline int MONSTERS_CanUse2Handed(D2UnitStrc* pUnit)
{
    Record_1400670E0* pRecord = MONSTERS_GetRecord(pUnit);
    if (!pRecord)
        return 0;
    return pRecord->nFlags3F & 0x20;
}
inline void MONSTERS_GetItemTypes(D2UnitStrc* pUnit, int* pType1, int* pType2)
{
    if (UNITS_IsMonster(pUnit))
    {
        Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nVersion, pUnit->dwClassId);
        if (pRecord)
        {
            *pType1 = pRecord->nItemType1;
            *pType2 = pRecord->nItemType2;
            return;
        }
    }
}

// 0x00000001402D5F10
bool sub_00000001402D5F10(Wearer_1402D5F10* pWearer, D2UnitStrc* pItem)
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
            if (nClass == sub_000000014022D230(pItem))
                return true;
        }
        if (!UNITS_IsMonster(pWearer->pUnit))
            return false;
    }
    if (!UNITS_IsMonster(pWearer->pUnit))
        return true;
    if (ITEMS_CheckItemFlag(pItem, 0x100))
        return false;
    if (sub_000000014022C5D0(pWearer->pUnit, pItem, 0))
        return false;

    const int nAct = HIRELING_GetAct(pWearer->pUnit);
    const bool bClass = HIRELING_CheckClass(pWearer->pUnit, pItem, nAct && bClassItem);
    if (nAct && (sub_000000014022CD00(pItem, 3) || sub_000000014022CD00(pItem, 0x25)))
        return bClass;

    const bool bHands = !(ITEMS_Is2Handed(pItem) && MONSTERS_CanUse2Handed(pWearer->pUnit));
    MONSTERS_GetItemTypes(pWearer->pUnit, &nType1, &nType2);
    if (bClass && bHands)
    {
        if (nType1 != -1 && sub_000000014022CD00(pItem, nType1))
            return true;
        if (nType2 != -1 && sub_000000014022CD00(pItem, nType2))
            return true;
    }
    return false;
}
