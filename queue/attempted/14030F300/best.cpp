// Builds packet 0x87 for an item: the current time in minutes, then either the owner's class (kind 2, when the item
// has one) or the item's own kind (1 for quality 7, 0 for quality 5), file index, unit id and extra word.
#include "D2Assert.h"

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
union ULARGE_INTEGER_14030F300
{
    struct
    {
        unsigned long LowPart, HighPart;
    };
    unsigned long long QuadPart;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct Extra_14030F300
{
    char pad0[4];
    unsigned short wValue;                  // 0x04
};
struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x000
    char pad004[0x30];
    unsigned short wFileIndex;              // 0x034
    char pad036[0xD0 - 0x36];
    Extra_14030F300* pExtra;                // 0x0D0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char pad0C[4];
    D2ItemDataStrc* pItemData;              // 0x10
};
struct Owner_14030F300
{
    char pad00[0x46];
    unsigned short wClass;                  // 0x46
};
Owner_14030F300* sub_00000001402734E0(D2UnitStrc* pItem, int nFlags);   // 0x00000001402734E0

#pragma pack(push, 1)
struct Packet87_14030F300
{
    unsigned char nCmd;                     // 0x00
    unsigned char n01;                      // 0x01
    char pad02[4];
    unsigned int dwUnitId;                  // 0x06
    unsigned short wClass;                  // 0x0A
    unsigned char nKind;                    // 0x0C
    int nMinutes;                           // 0x0D
    unsigned int dwExtra;                   // 0x11
};
#pragma pack(pop)

__forceinline void SetKind_14030F300(D2UnitStrc* pItem, Packet87_14030F300* pPacket)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    D2ItemDataStrc* pData = pItem->pItemData;
    if (pData)
    {
        if (pData->dwQualityNo == 7)
            pPacket->nKind = 1;
        else if (pData->dwQualityNo == 5)
            pPacket->nKind = 0;
    }
}

__forceinline unsigned short GetFileIndex_14030F300(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    D2_ASSERT(pItem->pItemData);
    return pItem->pItemData->wFileIndex;
}

__forceinline unsigned short GetExtra_14030F300(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return 0;
    Extra_14030F300* pExtra = pItem->pItemData->pExtra;
    return pExtra ? pExtra->wValue : 0;
}

// 0x000000014030F300
void sub_000000014030F300(D2UnitStrc* pItem, Packet87_14030F300* pPacket)
{
    pPacket->nCmd = 0x87;
    pPacket->n01 = 0;
    D2FileTimeStrc tTime;
    g_0000000141D1CA40(&tTime);
    ULARGE_INTEGER_14030F300 tStamp;
    tStamp.HighPart = tTime.dwHighDateTime;
    tStamp.LowPart = tTime.dwLowDateTime;
    long long nNanos = (long long)(tStamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    pPacket->nMinutes = (int)(nNanos / 60000000000ll);
    Owner_14030F300* pOwner = sub_00000001402734E0(pItem, 0);
    if (pOwner)
    {
        pPacket->nKind = 2;
        pPacket->wClass = pOwner->wClass;
        pPacket->dwUnitId = pItem ? pItem->dwUnitId : -1;
        pPacket->dwExtra = 0;
    }
    else
    {
        SetKind_14030F300(pItem, pPacket);
        pPacket->wClass = GetFileIndex_14030F300(pItem);
        pPacket->dwUnitId = pItem->dwUnitId;
        pPacket->dwExtra = GetExtra_14030F300(pItem);
    }
}
