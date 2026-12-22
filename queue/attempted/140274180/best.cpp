#include "D2Assert.h"

struct Record_14025BCE0
{
    char pad000[0xF8];
    int nType;                              // 0xF8
    char pad0FC[0x151 - 0xFC];
    unsigned char nTransform;               // 0x151
    unsigned char nInvTransform;            // 0x152
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char, unsigned);   // 0x000000014025BCE0
struct ItemType_1402613E0
{
    char pad00[0x2F];
    unsigned char nColor;                   // 0x2F
};
ItemType_1402613E0* sub_00000001402613E0(unsigned char, int);   // 0x00000001402613E0
int sub_0000000140273980(void* pObject, int nType);   // 0x0000000140273980

struct Unit
{
    int type;                               // 0x00
    unsigned classId;                       // 0x04
    char pad08[0x1BD - 0x08];
    unsigned char tableIndex;               // 0x1BD
};
extern unsigned char g_0000000141F58F00[];   // 0x0000000141F58F00

inline unsigned char ColorIndex_140274180(unsigned int nTransform, unsigned char nColor)
{
    if (nTransform - 1 <= 7 && nColor < 21)
        return (unsigned char)((nTransform << 5) + (nColor & 0x1F));
    return 0;
}

inline unsigned char* TransformTable_140274180(unsigned int nTable, unsigned char nColor)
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
    return &g_0000000141F58F00[((unsigned long long)nTable * 21 + nColor) * 256];
}

// The palette shift for an item shown on another: writes the colour index and returns the transform table (or
// none) for the item's colour under the base's transform (its inventory transform when bInventory is set).
// 0x0000000140274180
unsigned char* sub_0000000140274180(Unit* pBase, Unit* pItem, unsigned char* pColor, int bInventory)
{
    if (!pBase || !pItem || !sub_0000000140273980(pItem, 0x14))
        return nullptr;
    Record_14025BCE0* pItemRecord = sub_000000014025BCE0(pBase->tableIndex, pItem->classId);
    D2_ASSERT(pItemRecord);
    ItemType_1402613E0* pType = sub_00000001402613E0(pBase->tableIndex, pItemRecord->nType);
    Record_14025BCE0* pBaseRecord = sub_000000014025BCE0(pBase->tableIndex, pBase->classId);
    *pColor = ColorIndex_140274180(pBaseRecord->nTransform, pType->nColor);
    return TransformTable_140274180(bInventory ? pBaseRecord->nInvTransform : pBaseRecord->nTransform, pType->nColor);
}
