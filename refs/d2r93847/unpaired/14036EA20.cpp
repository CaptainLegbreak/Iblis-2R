// 0x000000014036EA20  D2Common\src\Items\Items.cpp
// D2R item getter: a byte of the item's Items.txt record (+0x14E), through a by-item-id helper D2R inlined here.
#include "D2Assert.h"

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

struct D2UnitStrc;

struct D2ItemsTxt
{
    char _unk0x00[0x14E];
    unsigned char nValue;   // +0x14E
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);                                     // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);  // 0x0000000140314110

static unsigned char sub_000000014036EA20_GetValueFromItemId(unsigned char nDataFlag, int nItemId)
{
    D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataFlag, nItemId);
#line 4242 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItemsTxtRecord);
    return pItemsTxtRecord->nValue;
}

// 0x000000014036EA20
unsigned char sub_000000014036EA20_GetItemsTxtValue(D2UnitStrc* pItem)
{
#line 4251 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem);
#line 4252 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(UNITS_GetUnitType(pItem) == UNIT_ITEM);
#line 4254 "D2Common\\src\\Items\\Items.cpp"
    const int nClassId = UNITS_GetUnitClassId(pItem, __FILE__, __LINE__);
    return sub_000000014036EA20_GetValueFromItemId(UNITS_GetDataSet(pItem), nClassId);
}
