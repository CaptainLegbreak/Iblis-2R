#include "D2Assert.h"

struct Record_140214DE0
{
    char pad000[0xF8];
    int nType;                              // 0xF8
    char pad0FC[0x151 - 0xFC];
    unsigned char nTransform;               // 0x151
    unsigned char nInvTransform;            // 0x152
};
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned);   // 0x0000000140214DE0
struct ItemType_14021A4E0
{
    char pad00[0x2F];
    unsigned char nColor;                   // 0x2F
};
ItemType_14021A4E0* sub_000000014021A4E0(unsigned char, int);   // 0x000000014021A4E0
int sub_000000014022CD00(void* pObject, int nType);   // 0x000000014022CD00

struct Unit
{
    int type;                               // 0x00
    unsigned classId;                       // 0x04
    char pad08[0x1BD - 0x08];
    unsigned char tableIndex;               // 0x1BD
};
extern unsigned char g_0000000141E69C90[];   // 0x0000000141E69C90

inline unsigned char ColorIndex_14022D520(unsigned int nTransform, unsigned char nColor)
{
    if (nTransform - 1 <= 7 && nColor < 21)
        return (unsigned char)((nTransform << 5) + (nColor & 0x1F));
    return 0;
}

inline unsigned char* TransformTable_14022D520(unsigned int nTable, unsigned char nColor)
{
    if (nTable >= 9 || nColor >= 21)
        return nullptr;
    switch (nTable)
    {
    case 0:
    case 3:
    case 4:
        return nullptr;
    }
    return &g_0000000141E69C90[((unsigned long long)nTable * 21 + nColor) * 256];
}

// The palette shift for an item shown on another: writes the colour index and returns the transform table (or
// none) for the item's colour under the base's transform (its inventory transform when bInventory is set).
// 0x000000014022D520
unsigned char* sub_000000014022D520(Unit* pBase, Unit* pItem, unsigned char* pColor, int bInventory)
{
    if (!pBase || !pItem || !sub_000000014022CD00(pItem, 0x14))
        return nullptr;
    Record_140214DE0* pItemRecord = sub_0000000140214DE0(pBase->tableIndex, pItem->classId);
    D2_ASSERT(pItemRecord);
    ItemType_14021A4E0* pType = sub_000000014021A4E0(pBase->tableIndex, pItemRecord->nType);
    Record_140214DE0* pBaseRecord = sub_0000000140214DE0(pBase->tableIndex, pBase->classId);
    *pColor = ColorIndex_14022D520(pBaseRecord->nTransform, pType->nColor);
    return TransformTable_14022D520(bInventory ? pBaseRecord->nInvTransform : pBaseRecord->nTransform, pType->nColor);
}
