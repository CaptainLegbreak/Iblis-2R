#include "D2Assert.h"
#include <stdlib.h>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2GameStrc;
// Where an item lies, and what lies next to it.
struct D2InvDataStrc
{
    char unk0x00[0x10];
    struct D2UnitStrc* pNextItem;           // 0x10
    char unk0x18;
    signed char nNodePos;                   // 0x19
};
struct D2ItemDataStrc
{
    char unk0x00[0xA0];
    D2InvDataStrc tInvData;                 // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[8];
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x128 - 0x18];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x1BD - 0x12C];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2InventoryStrc
{
    int dwSignature;                        // 0x00
    char unk0x04[0x0C];
    D2UnitStrc* pFirstItem;                 // 0x10
};
struct Record_140214DE0
{
    char unk0x000[0x80];
    int nValueA;                            // 0x080
};
struct Array_1400E8220
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
struct BitWriter_1402E55D0
{
    void* pData;                            // 0x00
    long long nBitCount;                    // 0x08
    long long nBytePos;                     // 0x10
    long long nBitPos;                      // 0x18
    int nError;                             // 0x20

    BitWriter_1402E55D0(void* pBuffer, unsigned long long nSize)
    {
        nBytePos = 0;
        pData = pBuffer;
        nBitPos = 0;
        nError = 0;
        nBitCount = nSize * 8;
    }
};
extern void* g_00000001416455D0[];   // 0x00000001416455D0
struct Callback_1402E55D0
{
    void** pVtbl;
};
struct Owner_1402C4E80;
struct Unit_1402C4E80;

// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390
Record_140214DE0* DATATBLS_GetItemsTxtRecord(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80
int ITEMS_CalculateTransactionCost(D2UnitStrc* pPlayer, D2UnitStrc* pItem, int nDifficulty, void* pQuestRecord, int nVendorId, int nTransactionType);   // 0x0000000140229F60
int sub_00000001402359F0(D2UnitStrc* pItem, BitWriter_1402E55D0* pWriter, int nA, int nB, int nC, Callback_1402E55D0* pCallback);   // 0x00000001402359F0

// What is worked out for one item: what it is worth, how many bytes it takes, and whether it is left out.
struct SavedItem_1402C8A80
{
    int bDropped;                           // 0x00
    int nIndex;                             // 0x04
    unsigned int nCost;                     // 0x08
    unsigned int nSize;                     // 0x0C
};
int sub_00000001402C8A50(const void* pFirst, const void* pSecond);   // 0x00000001402C8A50
// iblis: differs the sort takes these with plain pointers
int sub_00000001402C8A70(const void* pFirst, const void* pSecond);   // 0x00000001402C8A70
// iblis: differs the sort takes these with plain pointers

struct ByteArray_1402C8A80 : Array_1400E8220
{
    ByteArray_1402C8A80()
    {
        pData = nullptr;
        nCount = 0;
        nCapacity = 0;
        bNotOwned = 0;
    }
    ~ByteArray_1402C8A80()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

enum D2C_ItemInvPage { INVPAGE_0, INVPAGE_1 };
inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline int UNITS_CheckSecondaryFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->secondaryFlags & nFlag) != 0;
}
inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline D2UnitStrc* INVENTORY_UnitIsItem(D2UnitStrc* pItem)
{
    if (!pItem)
        return nullptr;
    if (UNITS_GetUnitType(pItem) != 4)
        return nullptr;
    return pItem;
}
inline D2InvDataStrc* ITEMS_GetInvData(D2UnitStrc* pItem)
{
    if (UNITS_GetUnitType(pItem) != 4)
        return nullptr;
    if (!pItem->pItemData)
        return nullptr;
    return &pItem->pItemData->tInvData;
}
inline int INVENTORY_GetItemNodePage(D2UnitStrc* pItem)
{
    if (!pItem)
        return 0;
    if (UNITS_GetUnitType(pItem) != 4)
        return 0;
    D2InvDataStrc* pInvData = ITEMS_GetInvData(pItem);
    if (!pInvData)
        return 0;
    return pInvData->nNodePos;
} 
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    if (!pItem)
        return nullptr;
    if (UNITS_GetUnitType(pItem) != 4)
        return nullptr;
    D2InvDataStrc* pInvData = ITEMS_GetInvData(pItem);
    if (!pInvData)
        return nullptr;
    return pInvData->pNextItem;
}
inline int ITEMS_GetBaseCode(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    D2_ASSERT(UNITS_GetUnitType(pItem) == 4);
    Record_140214DE0* pRecord = DATATBLS_GetItemsTxtRecord(pItem->nItemsTxtVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->nValueA;
}
inline unsigned long long GetBytesUsed(const BitWriter_1402E55D0* pWriter)
{
    unsigned long long nBytes = pWriter->nBytePos;
    if (pWriter->nBitPos)
        ++nBytes;
    return nBytes;
}
inline int GetItemSize(D2UnitStrc* pItem, char* pBuffer, unsigned long long nBufferSize, const Callback_1402E55D0& tCallback)
{
    BitWriter_1402E55D0 tWriter(pBuffer, nBufferSize);
    sub_00000001402359F0(pItem, &tWriter, 1, 1, 0, (Callback_1402E55D0*)&tCallback);
    if (tWriter.nError)
        return 0;
    return (int)GetBytesUsed(&tWriter);
}

// Works out which of the items still fit in a save of so many bytes, the ones worth most first, and marks the others.
// 0x00000001402C8A80
void sub_00000001402C8A80(D2GameStrc* pGame, SavedItem_1402C8A80* pItems, D2UnitStrc* pPlayer, D2InventoryStrc* pInventory, unsigned int nMaxSize)
{
    ByteArray_1402C8A80 tBuffer;
    sub_0000000140121390(&tBuffer, 0x4000);
    int nItems = 0;
    for (D2UnitStrc* pNode = INVENTORY_GetFirstItem(pInventory); pNode; pNode = INVENTORY_GetNextItem(pNode))
    {
        D2UnitStrc* pItem = INVENTORY_UnitIsItem(pNode);
        
        const int nPage = INVENTORY_GetItemNodePage(pNode);
        
        const int dwCode = ITEMS_GetBaseCode(pItem);
        const int nType = UNITS_GetUnitType(pItem);
        unsigned int nCost = (unsigned int)-1;
        if (UNITS_GetUnitType(pPlayer) == 0 && nPage == 1 && !UNITS_CheckSecondaryFlag(pItem, 0x8000) && nType == 4 && dwCode != ' xob')
            nCost = ITEMS_CalculateTransactionCost(pPlayer, pItem, 3, sub_00000001402C4E80((Owner_1402C4E80*)pGame, (Unit_1402C4E80*)pPlayer), 0x201, 0);
        Callback_1402E55D0 tCallback = {g_00000001416455D0};
        const int nSize = GetItemSize(pItem, tBuffer.pData, tBuffer.nCount, tCallback);
        pItems[nItems].nIndex = nItems;
        pItems[nItems].nCost = nCost;
        pItems[nItems].nSize = nSize;
        pItems[nItems].bDropped = 1;
        ++nItems;
    }
    qsort(pItems, nItems, sizeof(SavedItem_1402C8A80), sub_00000001402C8A50);
    unsigned int nTotal = 0;
    for (int i = 0; i < nItems; ++i)
    {
        if (nTotal + pItems[i].nSize > nMaxSize)
            break;
        pItems[i].bDropped = 0;
        nTotal += pItems[i].nSize;
    }
    qsort(pItems, nItems, sizeof(SavedItem_1402C8A80), sub_00000001402C8A70);
}
