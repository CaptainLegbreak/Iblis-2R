#include "D2Assert.h"

struct ItemsTxt_140214DE0
{
    unsigned char aUnk00[0x153];
    unsigned char bCompact;          // 0x153
};

struct D2UnitStrc;

struct ItemLinks_1402359F0
{
    unsigned char aUnk00[0x10];
    D2UnitStrc* pNextItem;           // 0x10
};

struct D2ItemDataStrc
{
    unsigned char aUnk00[0x18];
    unsigned int dwItemFlags;            // 0x18
    unsigned char aUnk1C[0xA0 - 0x1C];
    ItemLinks_1402359F0 tExtraData;      // 0xA0
};

struct D2UnitStrc
{
    int dwUnitType;                  // 0x00
    int dwClassId;                   // 0x04
    int dwUnitId;                    // 0x08
    int dwMode;                      // 0x0C
    D2ItemDataStrc* pItemData;       // 0x10
    unsigned char aUnk18[0x1BD - 0x18];
    unsigned char nItemsTxtVersion;  // 0x1BD
};

struct D2InventoryStrc
{
    unsigned int dwSignature;        // 0x00
    unsigned char aUnk04[0x10 - 0x04];
    D2UnitStrc* pFirstItem;          // 0x10
};

struct BitWriter_1402E55D0
{
    unsigned char* pData;            // 0x00
    unsigned long long nBitCount;    // 0x08
    unsigned long long nBytePos;     // 0x10
    unsigned long long nBitPos;      // 0x18
    int nError;                      // 0x20
};

struct Callback_1402E55D0;

ItemsTxt_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nItemId);   // 0x0000000140214DE0
// iblis: differs the same object, seen through the types this unit names
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
void sub_000000014075C470(BitWriter_1402E55D0* pWriter, unsigned int nValue, int nBits);   // 0x000000014075C470
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140233040(D2UnitStrc* pItem, BitWriter_1402E55D0* pWriter, int bSave, Callback_1402E55D0* pCallback);   // 0x0000000140233040
void sub_0000000140233600(D2UnitStrc* pItem, BitWriter_1402E55D0* pWriter, int bSave, int nC, Callback_1402E55D0* pCallback);   // 0x0000000140233600

inline bool IsItem(const D2UnitStrc* pItem)
{
    if (!pItem)
        return false;
    return pItem->dwUnitType == 4;
}

inline unsigned int GetItemFlags(const D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    if (!pItem->pItemData)
        return 0;
    return pItem->pItemData->dwItemFlags;
}

inline ItemsTxt_140214DE0* GetItemsTxt(const D2UnitStrc* pItem)
{
    return sub_0000000140214DE0(!pItem ? (unsigned char)0 : pItem->nItemsTxtVersion, !pItem ? 0xFFFFFFFF : pItem->dwClassId);
}

inline D2UnitStrc* GetFirstItem(D2UnitStrc* pUnit)
{
    D2InventoryStrc* pInventory = (D2InventoryStrc*)sub_0000000140236970(pUnit);
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory->pFirstItem;
    return nullptr;
}

inline D2UnitStrc* GetNextItem(const D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        ItemLinks_1402359F0* pLinks = &pItem->pItemData->tExtraData;
        if (pLinks)
            return pLinks->pNextItem;
    }
    return nullptr;
}

inline D2UnitStrc* AsItem(D2UnitStrc* pItem)
{
    return pItem->dwUnitType != 4 ? nullptr : pItem;
}

inline unsigned long long GetBitsUsed(const BitWriter_1402E55D0* pWriter) { return pWriter->nBytePos * 8 + pWriter->nBitPos; }

inline void AlignToByte(BitWriter_1402E55D0* pWriter)
{
    if (pWriter->nBitPos != 0)
    {
        ++pWriter->pData;
        ++pWriter->nBytePos;
        pWriter->nBitPos = 0;
        if (pWriter->nBytePos * 8 + pWriter->nBitPos < pWriter->nBitCount)
            *pWriter->pData = 0;
    }
}

inline int GetBytesUsed(const BitWriter_1402E55D0* pWriter)
{
    unsigned long long nBytes = pWriter->nBytePos;
    if (pWriter->nBitPos)
        ++nBytes;
    return (int)nBytes;
}

// Writes an item, and the items in its sockets, in packed form. Returns the number of bytes used so far.
// 0x00000001402359F0
int sub_00000001402359F0(D2UnitStrc* pItem, BitWriter_1402E55D0* pWriter, int bSave, int bSockets, int bGamble,
                         Callback_1402E55D0* pCallback)
{
    unsigned int dwFlags = GetItemFlags(pItem) & ~0x80000;
    ItemsTxt_140214DE0* pTxt = GetItemsTxt(pItem);
    D2_ASSERT(pTxt);
    dwFlags |= 0x800000;
    if (pTxt->bCompact)
        dwFlags |= 0x200000;
    if (bGamble)
    {
        dwFlags &= ~0x400000;
        dwFlags |= 0x2000000;
    }
    if (!bSave && !(dwFlags & 0x10))
        dwFlags &= ~0x800;
    D2_ASSERT(!bGamble || !(dwFlags & 0x10));
    sub_000000014075C470(pWriter, dwFlags, 32);
    if (dwFlags & 0x200000)
        sub_0000000140233040(pItem, pWriter, bSave, pCallback);
    else
        sub_0000000140233600(pItem, pWriter, bSave, bGamble, pCallback);
    if (!bGamble && bSockets)
    {
        for (D2UnitStrc* pSocketed = GetFirstItem(pItem); pSocketed; pSocketed = GetNextItem(pSocketed))
        {
            D2UnitStrc* pChild = AsItem(pSocketed);
            AlignToByte(pWriter);
            sub_00000001402359F0(pChild, pWriter, bSave, bSockets, 0, pCallback);
        }
    }
    return GetBytesUsed(pWriter);
}
