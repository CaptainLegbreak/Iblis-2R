#include "D2Assert.h"
#include <cstring>

struct ItemData
{
    int quality;                     // 0x00
    unsigned char aUnk04[0x14];
    unsigned int flags;              // 0x18
};

struct Unit
{
    int type;                        // 0x00
    unsigned int classId;            // 0x04
    unsigned char aUnk08[8];
    ItemData* data;                  // 0x10
    unsigned char aUnk18[0x1A5];
    unsigned char tableIndex;        // 0x1BD
};

struct Record_14025BCE0
{
    unsigned char aUnk000[0x80];
    unsigned int dwCode;             // 0x80
    unsigned char aUnk084[0xAA];
    short nType;                     // 0x12E
    unsigned char aUnk130[0xA];
    unsigned char nQuest;            // 0x13A
    unsigned char aUnk13B[0xC];
    unsigned char hasInventory;      // 0x147
    unsigned char aUnk148[0xE];
    unsigned char nUnk156;           // 0x156
};

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_000000014026E6D0(Unit* pItem);   // 0x000000014026E6D0
int IsA(void* pItem, int nType);   // 0x0000000140273980
unsigned char sub_0000000140272940(Unit* item);   // 0x0000000140272940

inline int GetItemQuality(Unit* pItem)
{
    if (pItem->type != 4 || !pItem->data)
        return 2;
    return pItem->data->quality;

}
inline int GetItemType(Unit* pItem)
{
    if (pItem->type != 4)
        return 0;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
    return pRecord ? pRecord->nType : -1;
}
inline bool IsItemType(Unit* pItem, int nType)
{
    if (pItem->type != 4)
        return false;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
    return pRecord && pRecord->nType == nType;

}
inline int CheckItemFlag(Unit* pItem, unsigned int dwFlag)
{
    if (pItem->type != 4 || !pItem->data)
        return 0;
    return pItem->data->flags & dwFlag;
}
inline int HasInventoryValue(Unit* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
    return pRecord ? pRecord->hasInventory : 0;
}
inline bool IsNonZero(int n)
{
    const int nNone = 0;
    return memcmp(&n, &nNone, 4) != 0;
}
inline int HasInventory(Unit* pItem)
{
    if (pItem->type != 4)
        return 0;
    return HasInventoryValue(pItem);
}

// The color of an item's name.
// 0x000000014009E4E0
int sub_000000014009E4E0(Unit* pItem)
{
    int nColor = 13;
    D2_ASSERT(pItem);
    switch (GetItemQuality(pItem))
    {
    case 6:
        nColor = 0x0F;
        break;
    case 8:
        nColor = 0x10;
        break;
    case 9:
        nColor = 0x11;
        break;
    case 4:
        nColor = 0x12;
        break;
    case 5:
        nColor = 0x13;
        break;
    case 7:
        nColor = 0x14;
        break;
    default:
        if (IsItemType(pItem, 0x4D))
            nColor = 0x15;
        else if (sub_000000014026E6D0(pItem) == 0x4E)
            nColor = 0x16;
        else if (sub_000000014026E6D0(pItem) == 0x4F)
            nColor = 0x17;
        else if (sub_000000014026E6D0(pItem) == 4)
            nColor = 0x18;
        else if (CheckItemFlag(pItem, 0x800) && IsNonZero(HasInventoryValue(pItem)) && sub_0000000140272940(pItem))
            nColor = 0x1B;
        else if (CheckItemFlag(pItem, 0x400000))
            nColor = 0x19;
        break;
    }
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
    if (pRecord->nQuest && pRecord->dwCode != 0x2067656C)
        nColor = 0x0E;
    if (pRecord->nUnk156)
        nColor = 0x1C;
    else if (IsA(pItem, 0x4B))
        nColor = 0x1A;
    return nColor;
}
