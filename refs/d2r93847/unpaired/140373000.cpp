// 0x0000000140373000  D2Common\src\Items\Items.cpp
// Item-type entry lookup by index, clamped to the type's entry count; a default entry when the unit is
// not an item or its type has no record. Not paired with Codex (the brief's ITEMS_GetAltGfx is another
// function); the shape is the classic Items.cpp accessor with D2R's asserts.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ItemTypeEntryStrc
{
    unsigned char unk0x00[0x20];
};
struct D2ItemTypesTxt
{
    unsigned char unk0x00[0x22];
    unsigned char nEntries;
    D2ItemTypeEntryStrc pEntries[1];
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int ITEMS_GetPrimaryType(D2UnitStrc* pItem);   // 0x0000000140372C90
unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ItemTypesTxt* DATATBLS_GetItemTypesTxtRecord(unsigned char nDataFlag, int nItemType);   // 0x000000014036A4B0

extern "C" D2ItemTypeEntryStrc* g_0000000142379798;   // 0x0000000142379798

// 0x0000000140373000
D2ItemTypeEntryStrc* sub_0000000140373000_GetItemTypeEntry(D2UnitStrc* pItem, int nIndex)
{
#line 1645 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem && UNITS_GetUnitType(pItem) == 4);
    if (pItem && UNITS_GetUnitType(pItem) == 4)
    {
        const int nItemType = ITEMS_GetPrimaryType(pItem);
        const unsigned char nDataFlag = UNITS_GetDataSet(pItem);
        D2ItemTypesTxt* pItemTypesTxtRecord = DATATBLS_GetItemTypesTxtRecord(nDataFlag, nItemType);
        if (pItemTypesTxtRecord)
        {
#line 1655 "D2Common\\src\\Items\\Items.cpp"
            D2_ASSERT(pItemTypesTxtRecord->nEntries > 0);
            const int nMax = pItemTypesTxtRecord->nEntries - 1;
            int nClamped = nIndex > 0 ? nIndex : 0;
            nClamped = nClamped < nMax ? nClamped : nMax;
            return &pItemTypesTxtRecord->pEntries[nClamped];
        }
    }

    return g_0000000142379798;
}
