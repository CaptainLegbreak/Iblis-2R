extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14025BCE0
{
    char data[0x1C0];
};

struct ItemData_140571980
{
    unsigned char pad00[0x18];
    unsigned int dwItemFlags;      // 0x18
};

struct Item_14026E580
{
    int nUnitType;                 // 0x00
    int nClassId;                  // 0x04
    unsigned char pad08[0x08];
    ItemData_140571980* pItemData; // 0x10
    unsigned char pad18[0x1A5];
    unsigned char nVersion;        // 0x1BD
};

Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
unsigned char sub_000000014026E580(Item_14026E580* pItem);   // 0x000000014026E580

inline unsigned int CheckItemFlag_140571980(Item_14026E580* pItem, unsigned int dwFlag)
{
    return pItem->pItemData->dwItemFlags & dwFlag;
}

inline Record_14025BCE0* GetItemRecord_140571980(Item_14026E580* pItem)
{
    if (pItem && pItem->nUnitType == 4)
        return sub_000000014025BCE0(pItem->nVersion, pItem->nClassId);
    return nullptr;
}

// For an item with flag 0x400000 whose record kind is 5, 6 or 7, or kind 10 with code 0x46 or 0x6A, returns 2 when
// its byte at record+0x124 is 7 and 1 otherwise; any other unit keeps the given value.
// 0x0000000140571980
int sub_0000000140571980(const int* pDefault, Item_14026E580* pItem)
{
    int nResult = *pDefault;
    if (pItem && pItem->nUnitType == 4 && pItem->pItemData)
    {
        unsigned int dwFlags = CheckItemFlag_140571980(pItem, 0x400000);
        // non-original: compiler barrier, keeps the original order of the statements around it
        _ReadWriteBarrier();
        if (!dwFlags)
            return nResult;
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->nClassId);
        D2_ASSERT(pRecord);
        switch ((unsigned char)pRecord->data[0x124])
        {
        case 5:
        case 6:
        case 7:
            break;
        case 10:
        {
            Record_14025BCE0* pOther = GetItemRecord_140571980(pItem);
            if (!pOther)
                return nResult;
            unsigned short nCode = *reinterpret_cast<unsigned short*>(&pOther->data[0x12E]);
            if (nCode != 0x46 && nCode != 0x6A)
                return nResult;
            break;
        }
        default:
            return nResult;
        }
        nResult = 1 + (sub_000000014026E580(pItem) == 7);
    }
    return nResult;
}
