#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct ItemData_14022DDC0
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
    ItemData_14022DDC0* pItemData;          // 0x10
    char _unk0x18[0x1A5];
    unsigned char tableIndex;               // 0x1BD
};

struct ItemsTxt_14022DDC0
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

struct Record_14022DDC0
{
    char _unk0x00[0x10];
    unsigned char nFlag10;                  // 0x10
};

struct Link_14022DDC0
{
    int nMagic;                             // 0x00
    char _unk0x04[0x0C];
    int* pTarget;                           // 0x10
};

ItemsTxt_14022DDC0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex); // 0x0000000140214DE0
// iblis: differs the recovered declaration uses the verified items record type
Record_14022DDC0* sub_0000000140226B90(uint8_t nVersion, int nId); // 0x0000000140226B90
// iblis: differs the recovered declaration uses its own record type
int sub_0000000140227820(D2UnitStrc* pItem); // 0x0000000140227820
Link_14022DDC0* sub_0000000140236970(D2UnitStrc* pUnit); // 0x0000000140236970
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

// 0x000000014022DDC0
int sub_000000014022DDC0(D2UnitStrc* pItem)
{
    if (sub_0000000140227820(pItem) == 4)
        return 0;

    if (GetItemFlags(pItem) & 0x1000)
        return 0;

    uint32_t dwClassId = !pItem ? -1 : pItem->dwClassId;
    ItemsTxt_14022DDC0* pRecord = sub_0000000140214DE0(pItem ? pItem->tableIndex : 0, dwClassId);
    D2_ASSERT(pRecord);
    if (!(pRecord->nFlagsE4 & 1))
        return 0;

    if (pItem && pItem->tableIndex == 1 && pItem->dwUnitType == 4)
    {
        ItemsTxt_14022DDC0* pBase = sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
        Record_14022DDC0* pType = sub_0000000140226B90(pItem->tableIndex, pBase ? pBase->nType : -1);
        if (pType && pType->nFlag10)
            return 0;
    }

    if (sub_0000000140214DE0(pItem ? pItem->tableIndex : 0, dwClassId)->nFlag13A)
    {
        D2_ASSERT(pItem);
        D2_ASSERT(pItem->dwUnitType == 4);
        ItemsTxt_14022DDC0* pCode = sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
        if (!pCode || pCode->dwCode != ' gel')
            return 0;
    }

    Link_14022DDC0* pLink = sub_0000000140236970(pItem);
    if (pLink && pLink->nMagic == 0x1020304 && pLink->pTarget && *pLink->pTarget == 4)
        return 0;

    if (GetItemFlags(pItem) & 0x800)
        return 0;

    uint32_t dwQuality = GetItemQuality(pItem);
    if (dwQuality >= 4 && dwQuality <= 9)
        return 0;
    return 1;
}
