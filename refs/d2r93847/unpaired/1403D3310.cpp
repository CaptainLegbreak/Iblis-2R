#include "D2Assert.h"
struct D2UnitStrc;
struct D2ItemsTxt
{
    unsigned char pad0000[0xD4];
    int nBaseStatD4;
    int nBaseStatD8;
};
struct D2ItemModContextStrc;
int ITEMS_CheckItemTypeId(D2UnitStrc*, int); // 0x0000000140373890
void sub_000000014043CB60(D2UnitStrc*); // 0x000000014043CB60
int UNITS_GetUnitClassId(D2UnitStrc*, const char*, int); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc*); // 0x000000014034A0E0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char, int); // 0x0000000140314110
int ITEMS_CheckItemFlag(D2UnitStrc*, unsigned int, int, const char*); // 0x000000014036E2D0
void sub_00000001402F7940(D2UnitStrc*, int, int, int); // 0x00000001402F7940
int ITEMS_GetItemQuality(D2UnitStrc*); // 0x000000014036CF60
void sub_00000001403D3670(int, D2ItemModContextStrc*, D2UnitStrc*, void*, int, int); // 0x00000001403D3670
// 0x00000001403D3310
void ITEMMODS_ApplyBaseProperties(D2ItemModContextStrc* pContext, D2UnitStrc* pItem)
{
    if (ITEMS_CheckItemTypeId(pItem, 0x2D))
        sub_000000014043CB60(pItem);
    if (ITEMS_CheckItemTypeId(pItem, 0x32))
    {
#line 1627 "D2Common\\src\\Items\\ItemMods.cpp"
        const int nClass = UNITS_GetUnitClassId(pItem, __FILE__, __LINE__);
        const unsigned char nDataSet = UNITS_GetDataSet(pItem);
        D2ItemsTxt* pRecord = DATATBLS_GetItemsTxtRecord(nDataSet, nClass);
#line 1628 "D2Common\\src\\Items\\ItemMods.cpp"
        D2_ASSERT(pRecord);
        const int nBaseStat = ITEMS_CheckItemFlag(pItem, 0x10000000, 1629, __FILE__) ? pRecord->nBaseStatD8 : pRecord->nBaseStatD4;
        sub_00000001402F7940(pItem, 0x1F, nBaseStat, 0);
    }
    if (ITEMS_GetItemQuality(pItem) != 2)
        sub_00000001403D3670(ITEMS_GetItemQuality(pItem) == 7 ? 3 : 4, pContext, pItem, nullptr, 0, 0);
}
