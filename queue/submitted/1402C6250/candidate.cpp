// Builds packet 0x87 for an item: the current time in minutes, then either the owner's class (kind 2, when the item
// has one) or the item's own kind (1 for quality 7, 0 for quality 5), file index, unit id and extra word.
#include "D2Assert.h"

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
union ULARGE_INTEGER_1402C6250
{
    struct
    {
        unsigned long LowPart, HighPart;
    };
    unsigned long long QuadPart;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct Extra_1402C6250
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
    Extra_1402C6250* pExtra;                // 0x0D0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char pad0C[4];
    D2ItemDataStrc* pItemData;              // 0x10
};
struct Owner_1402C6250
{
    char pad00[0x46];
    unsigned short wClass;                  // 0x46
};
Owner_1402C6250* sub_000000014022C850(D2UnitStrc* pItem);   // 0x000000014022C850
// iblis: differs the same object, seen through the types this unit names

#pragma pack(push, 1)
struct Packet87_1402C6250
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

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    return pItem->pItemData;

}

inline int ITEMS_GetItemQuality(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4 || !pItem->pItemData)
        return 2;
    return pItem->pItemData->dwQualityNo;
}

inline unsigned short ITEMS_GetFileIndex(D2UnitStrc* pItem)
{
    D2ItemDataStrc* pData = ITEMS_GetItemData(pItem);
    D2_ASSERT(pData);
    return pData->wFileIndex;

}

inline unsigned short GetExtra_1402C6250(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return 0;
    Extra_1402C6250* pExtra = pItem->pItemData->pExtra;
    if (!pExtra)
        return 0;
    return pExtra->wValue;

}
inline unsigned int GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

// 0x00000001402C6250
void sub_00000001402C6250(D2UnitStrc* pItem, Packet87_1402C6250* pPacket)
{
    pPacket->nCmd = 0x87;
    pPacket->n01 = 0;
    D2FileTimeStrc tTime;
    g_0000000141C2D868(&tTime);
    ULARGE_INTEGER_1402C6250 tStamp;
    tStamp.HighPart = tTime.dwHighDateTime;
    tStamp.LowPart = tTime.dwLowDateTime;
    long long nNanos = (long long)(tStamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    pPacket->nMinutes = (int)(nNanos / 60000000000ll);
    Owner_1402C6250* pOwner = sub_000000014022C850(pItem);
    if (pOwner)
    {
        pPacket->nKind = 2;
        pPacket->wClass = pOwner->wClass;
        pPacket->dwUnitId = GetUnitId(pItem);
        pPacket->dwExtra = 0;
    }
    else
    {
        const int nQuality = ITEMS_GetItemQuality(pItem);
        if (nQuality == 7)
            pPacket->nKind = 1;
        else if (nQuality == 5)
            pPacket->nKind = 0;
        pPacket->wClass = ITEMS_GetFileIndex(pItem);
        pPacket->dwUnitId = pItem->dwUnitId;
        pPacket->dwExtra = GetExtra_1402C6250(pItem);
    }
}
