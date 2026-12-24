#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    char unk0x04[0x14];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x18];
    int dwFileIndex;                        // 0x34
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    D2ItemDataStrc* pItemData;              // 0x10
};

#pragma pack(push, 1)
struct ItemLook_1403A02F0
{
    int nCode;                              // 0x00
    unsigned char nColor;                   // 0x04
    unsigned char nQuality;                 // 0x05
    unsigned short wFileIndex;              // 0x06
    unsigned char nFlags;                   // 0x08
    char unk0x09[3];
};
struct PlayerLook_1403A02F0
{
    char unk0x00[0xFB];
    ItemLook_1403A02F0 aItems[1];           // 0xFB
};
#pragma pack(pop)

int sub_000000014026E470(D2UnitStrc* pUnit);   // 0x000000014026E470
void* sub_00000001402742C0(D2UnitStrc* pPlayer, D2UnitStrc* pItem, unsigned char* pColor, int nTransType);   // 0x00000001402742C0

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

inline int ITEMS_GetItemQuality(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwQualityNo;
    return 2;
}

inline int ITEMS_GetFileIndex(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    D2_ASSERT(pItem->pItemData);
    return pItem->pItemData->dwFileIndex;
}

// Describes one worn item of a player for the look record: code, colour, quality, file index, and whether it is ethereal
// or unusable.
// 0x00000001403A02F0
int sub_00000001403A02F0(int nIndex, D2UnitStrc* pPlayer, D2UnitStrc* pItem, PlayerLook_1403A02F0* pLook)
{
    if (!pPlayer || !pItem || !pLook)
        return 0;

    pLook->aItems[nIndex].nCode = sub_000000014026E470(pItem);
    if (!sub_00000001402742C0(pPlayer, pItem, &pLook->aItems[nIndex].nColor, 0))
        pLook->aItems[nIndex].nColor = 0xFF;
    else
        ++pLook->aItems[nIndex].nColor;
    pLook->aItems[nIndex].nQuality = (unsigned char)ITEMS_GetItemQuality(pItem);
    pLook->aItems[nIndex].wFileIndex = (unsigned short)ITEMS_GetFileIndex(pItem);
    if (ITEMS_CheckItemFlag(pItem, 0x400000))
        pLook->aItems[nIndex].nFlags |= 1;
    if (ITEMS_CheckItemFlag(pItem, 0x4000) || ITEMS_CheckItemFlag(pItem, 0x100))
        pLook->aItems[nIndex].nFlags |= 2;
    return 1;
}
