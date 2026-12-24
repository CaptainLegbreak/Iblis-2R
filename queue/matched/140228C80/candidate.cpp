#include <cstdint>

#include "D2Assert.h"

struct D2ItemsTxt
{
    unsigned char reserved[0x142];
    unsigned char nField142;                // 0x142
};

struct Unit_0000000140228C80
{
    int type;                               // 0x000
    int classId;                            // 0x004
    unsigned char reserved[0x1BD - 8];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

// 0x0000000140228C80
int sub_0000000140228C80(Unit_0000000140228C80* pItem)
{
    if (pItem && pItem->type == 4)
    {
        D2ItemsTxt* pTxt = ((D2ItemsTxt*)sub_0000000140214DE0(pItem->tableIndex, pItem->classId));
        D2_ASSERT(pTxt);
        return pTxt->nField142;
    }
    return 0;
}
