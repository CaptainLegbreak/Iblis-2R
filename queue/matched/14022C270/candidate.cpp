// iblis: std:c++17
#include <emmintrin.h>
#include "D2Assert.h"

struct Unit;
struct Link_14022C270
{
    char unk0x00[0x10];
    Unit* pNext;                            // 0x10
};
struct ItemData_14022C270
{
    char unk0x00[0xA0];
    Link_14022C270 tLink;                   // 0xA0
};
struct Unit
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    char unk0x08[0x8];
    ItemData_14022C270* pItemData;          // 0x10
    char unk0x18[0x1A5];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Inventory_14022C270
{
    unsigned int nSignature;                // 0x00
    char unk0x04[0xC];
    Unit* pFirstItem;                       // 0x10
};
struct Record_140214DE0
{
    char unk0x00[0x12E];
    short wType;                            // 0x12E
    char unk0x130[0x17];
    unsigned char hasInventory;             // 0x147
    char unk0x148[0x78];
};
struct ItemTypeRecord
{
    char unk0x00[0xE6];
    unsigned char nE6;                      // 0xE6
    char unk0xE7;
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
ItemTypeRecord* sub_0000000140226B90(unsigned char nVersion, int nId);   // 0x0000000140226B90
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970

struct IMemory_14022C270
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14022C270* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct IntVector_14022C270
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    int* begin() const { return pData; }
    int* end() const { return pData + nSize; }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            int* const pNew = static_cast<int*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(int), 16));
            int* pTo = pNew;
            for (int *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pTo)
                *pTo = *p;
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const int& nValue)
    {
        const unsigned long long nIndex = &nValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        int* const pTo = pData + nSize;
        if (nIndex < nSize)
            *pTo = pData[nIndex];
        else
            *pTo = nValue;
        ++nSize;
    }
};

inline bool Contains(const IntVector_14022C270& tList, int nValue)
{
    for (int n : tList)
    {
        if (n == nValue)
            return true;
    }
    return false;
}
inline int ITEMS_HasInventoryValue(Unit* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->nClassId);
    if (!pRecord)
        return 0;
    return pRecord->hasInventory; 
}
inline int ITEMS_HasInventory(Unit* pItem) { return ITEMS_HasInventoryValue(pItem); }
// Non-original: the way through a vector register (no code comes of it) keeps the flag as a value, as the original does.
__forceinline int Keep(int n) { return _mm_cvtsi128_si32(_mm_cvtsi32_si128(n)); }
inline int ITEMS_GetItemType(Unit* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->nClassId);
    D2_ASSERT(pRecord);
    return pRecord->wType;
}
inline bool ITEMS_CheckTypeFlag(Unit* pItem)
{
    const int nItemType = ITEMS_GetItemType(pItem);
    if (!nItemType)
        return false;
    ItemTypeRecord* pType = sub_0000000140226B90(pItem->nItemsTxtVersion, nItemType);
    return pType && pType->nE6;
}
inline Unit* INVENTORY_GetFirstItem(Inventory_14022C270* pInventory)
{
    if (!pInventory || pInventory->nSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline Link_14022C270* ItemLink(Unit* p)
{
    if (!p || p->nType != 4 || !p->pItemData)
        return nullptr;
    return &p->pItemData->tLink;
}
inline Unit* INVENTORY_GetNextItem(Unit* pItem)
{
    Link_14022C270* pLink = ItemLink(pItem);
    return pLink ? pLink->pNext : nullptr;
}

// Adds the types of the items in an item's own inventory to a list, each type once. Returns how many were added.
// 0x000000014022C270
int sub_000000014022C270(Unit* pItem, IntVector_14022C270* pTypes)
{
    if (!pTypes)
        return 0;
    int nAdded = 0;
    if (!pItem || pItem->nType != 4 || !Keep(ITEMS_HasInventory(pItem)))
        return 0;
    Inventory_14022C270* pInventory = static_cast<Inventory_14022C270*>(sub_0000000140236970(pItem));
    if (!pInventory)
        return 0;
    for (Unit* pInner = INVENTORY_GetFirstItem(pInventory); pInner; pInner = INVENTORY_GetNextItem(pInner))
    {
        if (pInner->nType != 4)
            break;
        if (!ITEMS_CheckTypeFlag(pInner))
            continue;
        Record_140214DE0* pRecord = sub_0000000140214DE0(pInner->nItemsTxtVersion, pInner->nClassId);
        if (!pRecord)
            continue;
        const int nType = pRecord->wType;
        if (Contains(*pTypes, nType))
            continue;
        pTypes->PushBack(nType);
        ++nAdded;
    }
    return nAdded;
}
