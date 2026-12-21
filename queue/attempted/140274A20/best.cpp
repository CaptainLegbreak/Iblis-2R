#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct ItemData_140274A20
{
    uint32_t dwQualityNo;                   // 0x00
    char _unk0x04[0x14];
    uint32_t dwItemFlags;                   // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char _unk0x08[0x08];
    ItemData_140274A20* pItemData;          // 0x10
    char _unk0x18[0x1A5];
    unsigned char tableIndex;               // 0x1BD
};

struct ItemsTxt_140274A20
{
    char _unk0x00[0x80];
    uint32_t dwCode;                        // 0x80
    char _unk0x84[0x60];
    unsigned char nFlagsE4;                 // 0xE4
    char _unk0xE5[0x49];
    short nType;                            // 0x12E
    char _unk0x130[0x0A];
    unsigned char nFlag13A;                 // 0x13A
};

struct Record_140274A20
{
    char _unk0x00[0x10];
    unsigned char nFlag10;                  // 0x10
};

struct Link_140274A20
{
    int nMagic;                             // 0x00
    char _unk0x04[0x0C];
    int* pTarget;                           // 0x10
};

ItemsTxt_140274A20* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex); // 0x000000014025BCE0
// iblis: differs the recovered declaration uses the verified items record type
Record_140274A20* sub_000000014026DAD0(uint8_t nVersion, int nId); // 0x000000014026DAD0
// iblis: differs the recovered declaration uses its own record type
int sub_000000014026E6D0(D2UnitStrc* pItem); // 0x000000014026E6D0
Link_140274A20* sub_000000014027D6D0(D2UnitStrc* pUnit); // 0x000000014027D6D0
// iblis: differs the recovered declaration uses its own unit type

static inline uint32_t GetItemFlags(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags;
    return 0;
}

static inline uint32_t GetItemQuality(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwQualityNo;
    return 0;
}

// 0x0000000140274A20
int sub_0000000140274A20(D2UnitStrc* pItem)
{
    if (sub_000000014026E6D0(pItem) == 4)
        return 0;

    if (GetItemFlags(pItem) & 0x1000)
        return 0;

    uint32_t dwClassId = !pItem ? -1 : pItem->dwClassId;
    ItemsTxt_140274A20* pRecord = sub_000000014025BCE0(pItem ? pItem->tableIndex : 0, dwClassId);
    D2_ASSERT(pRecord);
    if (!(pRecord->nFlagsE4 & 1))
        return 0;

    if (pItem && pItem->tableIndex == 1 && pItem->dwUnitType == 4)
    {
        ItemsTxt_140274A20* pBase = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
        Record_140274A20* pType = sub_000000014026DAD0(pItem->tableIndex, pBase ? pBase->nType : -1);
        if (pType && pType->nFlag10)
            return 0;
    }

    if (sub_000000014025BCE0(pItem ? pItem->tableIndex : 0, dwClassId)->nFlag13A)
    {
        D2_ASSERT(pItem);
        D2_ASSERT(pItem->dwUnitType == 4);
        ItemsTxt_140274A20* pCode = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
        if (!pCode || pCode->dwCode != ' gel')
            return 0;
    }

    Link_140274A20* pLink = sub_000000014027D6D0(pItem);
    if (pLink && pLink->nMagic == 0x1020304 && pLink->pTarget && *pLink->pTarget == 4)
        return 0;

    if (GetItemFlags(pItem) & 0x800)
        return 0;

    uint32_t dwQuality = GetItemQuality(pItem);
    if (dwQuality >= 4 && dwQuality <= 9)
        return 0;
    return 1;
}
