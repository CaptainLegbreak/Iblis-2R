#include "D2Assert.h"

struct ItemsTxt_14025BCE0
{
    unsigned char aUnk00[0x153];
    unsigned char bCompact;          // 0x153
};

struct D2UnitStrc;

struct ItemLinks_14027C790
{
    unsigned char aUnk00[0x10];
    D2UnitStrc* pNextItem;           // 0x10
};

struct D2ItemDataStrc
{
    unsigned char aUnk00[0x18];
    unsigned int dwFlags;            // 0x18
    unsigned char aUnk1C[0xA0 - 0x1C];
    ItemLinks_14027C790 tLinks;      // 0xA0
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

struct BitWriter_14032E870
{
    unsigned char* pData;            // 0x00
    unsigned long long nBitCount;    // 0x08
    unsigned long long nBytePos;     // 0x10
    unsigned long long nBitPos;      // 0x18
    int nError;                      // 0x20
};

struct Callback_14032E870;

ItemsTxt_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nItemId);   // 0x000000014025BCE0
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
void sub_00000001407CD3B0(BitWriter_14032E870* pWriter, unsigned int nValue, int nBits);   // 0x00000001407CD3B0
void sub_0000000140279DE0(D2UnitStrc* pItem, BitWriter_14032E870* pWriter, int bSave, Callback_14032E870* pCallback);   // 0x0000000140279DE0
void sub_000000014027A3A0(D2UnitStrc* pItem, BitWriter_14032E870* pWriter, int bSave, int nC, Callback_14032E870* pCallback);   // 0x000000014027A3A0

inline bool IsItem(const D2UnitStrc* pItem)
{
    if (!pItem)
        return false;
    return pItem->dwUnitType == 4;
}

inline unsigned int GetItemFlags(const D2UnitStrc* pItem)
{
    return IsItem(pItem) && pItem->pItemData ? pItem->pItemData->dwFlags : 0;
}

inline int GetClassId(const D2UnitStrc* pItem)
{
    if (!pItem)
        return -1;
    return pItem->dwClassId;
}

inline unsigned char GetTableVersion(const D2UnitStrc* pItem)
{
    if (!pItem)
        return 0;
    return pItem->nItemsTxtVersion;
}

inline ItemsTxt_14025BCE0* GetItemsTxt(const D2UnitStrc* pItem)
{
    const int nClassId = GetClassId(pItem);
    return sub_000000014025BCE0(GetTableVersion(pItem), nClassId);
}

inline D2UnitStrc* GetFirstItem(D2UnitStrc* pUnit)
{
    D2InventoryStrc* pInventory = (D2InventoryStrc*)sub_000000014027D6D0(pUnit);
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory->pFirstItem;
    return nullptr;
}

inline D2UnitStrc* GetNextItem(const D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        ItemLinks_14027C790* pLinks = &pItem->pItemData->tLinks;
        if (pLinks)
            return pLinks->pNextItem;
    }
    return nullptr;
}

inline D2UnitStrc* AsItem(D2UnitStrc* pItem)
{
    return pItem->dwUnitType != 4 ? nullptr : pItem;
}

inline unsigned long long GetBitsUsed(const BitWriter_14032E870* pWriter) { return pWriter->nBytePos * 8 + pWriter->nBitPos; }

inline void AlignToByte(BitWriter_14032E870* pWriter)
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

inline int GetBytesUsed(const BitWriter_14032E870* pWriter)
{
    unsigned long long nBytes = pWriter->nBytePos;
    if (pWriter->nBitPos)
        ++nBytes;
    return (int)nBytes;
}

// Writes an item, and the items in its sockets, in packed form. Returns the number of bytes used so far.
// 0x000000014027C790
int sub_000000014027C790(D2UnitStrc* pItem, BitWriter_14032E870* pWriter, int bSave, int bSockets, int bGamble,
                         Callback_14032E870* pCallback)
{
    unsigned int dwFlags = GetItemFlags(pItem) & ~0x80000;
    ItemsTxt_14025BCE0* pTxt = GetItemsTxt(pItem);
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
    sub_00000001407CD3B0(pWriter, dwFlags, 32);
    if (dwFlags & 0x200000)
        sub_0000000140279DE0(pItem, pWriter, bSave, pCallback);
    else
        sub_000000014027A3A0(pItem, pWriter, bSave, bGamble, pCallback);
    if (!bGamble && bSockets)
    {
        for (D2UnitStrc* pSocketed = GetFirstItem(pItem); pSocketed; pSocketed = GetNextItem(pSocketed))
        {
            D2UnitStrc* pChild = AsItem(pSocketed);
            AlignToByte(pWriter);
            sub_000000014027C790(pChild, pWriter, bSave, bSockets, 0, pCallback);
        }
    }
    return GetBytesUsed(pWriter);
}
