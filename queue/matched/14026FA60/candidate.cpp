#include <cstdint>

#include "D2Assert.h"

struct D2ItemsTxt
{
    unsigned char reserved[0x142];
    unsigned char nField142;                // 0x142
};

struct Unit_000000014026FA60
{
    int type;                               // 0x000
    int classId;                            // 0x004
    unsigned char reserved[0x1BD - 8];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

// 0x000000014026FA60
int sub_000000014026FA60(Unit_000000014026FA60* pItem)
{
    if (pItem && pItem->type == 4)
    {
        D2ItemsTxt* pTxt = ((D2ItemsTxt*)sub_000000014025BCE0(pItem->tableIndex, pItem->classId));
        D2_ASSERT(pTxt);
        return pTxt->nField142;
    }
    return 0;
}
