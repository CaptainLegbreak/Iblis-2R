// 0x0000000140373490  D2Common\src\Items\Items.cpp
// D2R-only item getter: a 16-bit Items.txt field (+0x118) of an item unit, with 1 and a missing record read as 100.
#include "D2Assert.h"

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

struct D2UnitStrc;

struct D2ItemsTxt
{
    char _unk0x00[0x118];
    unsigned short wValue;   // +0x118
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);                                     // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);  // 0x0000000140314110

// 0x0000000140373490
unsigned short sub_0000000140373490_GetItemsTxtValue(D2UnitStrc* pItem)
{
#line 3955 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem && UNITS_GetUnitType(pItem) == UNIT_ITEM);
    if (pItem && UNITS_GetUnitType(pItem) == UNIT_ITEM)
    {
#line 3960 "D2Common\\src\\Items\\Items.cpp"
        const int nClassId = UNITS_GetUnitClassId(pItem, __FILE__, __LINE__);
        D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(UNITS_GetDataSet(pItem), nClassId);
#line 3962 "D2Common\\src\\Items\\Items.cpp"
        D2_ASSERT(pItemsTxtRecord);
        if (pItemsTxtRecord && pItemsTxtRecord->wValue != 1)
            return pItemsTxtRecord->wValue;
    }
    return 100;
}
