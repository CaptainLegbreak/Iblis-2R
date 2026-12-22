#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct ItemData_14032B810
{
    unsigned char aUnk00[0x18];
    unsigned int dwFlags;            // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                  // 0x00
    int dwClassId;                   // 0x04
    int dwUnitId;                    // 0x08
    int dwMode;                      // 0x0C
    ItemData_14032B810* pItemData;   // 0x10
};

struct D2GameStrc
{
    unsigned char aUnk00[0x106];
    unsigned char nItemsTxtVersion;  // 0x106
};

// Which item to make, and where.
struct ItemPlace_14032B810
{
    int nClassId;                    // 0x00
    unsigned short nX;               // 0x04
    unsigned short nY;               // 0x06
    unsigned char nMode;             // 0x08
    unsigned char aUnk09[3];
    unsigned int dwFlags;            // 0x0C
    unsigned char aUnk10[4];
    int nSocketed;                   // 0x14
};

struct BitWriter_14032E870
{
    void* pData;                     // 0x00
    unsigned long long nBitCount;    // 0x08
    unsigned long long nBytePos;     // 0x10
    unsigned long long nBitPos;      // 0x18
    int nError;                      // 0x20
};

extern void* g_0000000141731C28[];   // 0x0000000141731C28
struct Callback_14032E870
{
    void** pVtbl;
};

int sub_000000014027C790(D2UnitStrc* pItem, BitWriter_14032E870* pWriter, int nA, int nB, int nC, Callback_14032E870* pCallback);   // 0x000000014027C790
int sub_0000000140279650(unsigned char nVersion, const void* pData, unsigned long long nSize, int bSave, ItemPlace_14032B810* pPlace,
                         int nVersionSaved);   // 0x0000000140279650
D2UnitStrc* sub_000000014032B810(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const void* pData, int nSize, int nError,
                                 const ItemPlace_14032B810* pPlace, int* pBytesUsed, int nVersion);   // 0x000000014032B810
D2ActiveRoomStrc* sub_000000014027EBF0(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
int sub_000000014031CF90(D2GameStrc* pGame, D2UnitStrc* pItem, int nSocketedId, int nItemId, int nMode);   // 0x000000014031CF90
void sub_000000014032EB40(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014032EB40
void sub_000000014032EC20(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014032EC20

inline ItemData_14032B810* GetItemData(D2UnitStrc* pItem)
{
    ItemData_14032B810* pData = nullptr;
    if (pItem && pItem->dwUnitType == 4)
        pData = pItem->pItemData;
    return pData;
}

inline void SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, bool bSet)
{
    ItemData_14032B810* pData = GetItemData(pItem);
    if (pData)
    {
        if (bSet)
            pData->dwFlags |= dwFlag;
        else
            pData->dwFlags &= ~dwFlag;
    }
}

inline int GetBytesUsed(const BitWriter_14032E870* pWriter)
{
    if (pWriter->nError)
        return 0;
    unsigned long long nBytes = pWriter->nBytePos;
    if (pWriter->nBitPos)
        ++nBytes;
    return (int)nBytes;
}

inline int WriteItem(D2UnitStrc* pItem, void* pBuffer, unsigned long long nSize)
{
    BitWriter_14032E870 tWriter = {pBuffer, nSize * 8, 0, 0, 0};
    Callback_14032E870 tCallback = {g_0000000141731C28};
    sub_000000014027C790(pItem, &tWriter, 1, 1, 0, &tCallback);
    return GetBytesUsed(&tWriter);
}

// Makes a copy of an item, with the items in its sockets, by writing it in its packed form and reading that back.
// 0x000000014032E870
D2UnitStrc* sub_000000014032E870(D2GameStrc* pGame, D2UnitStrc* pItem)
{
    unsigned char aBuffer[0x400];
    D2ActiveRoomStrc* pRoom = sub_000000014027EBF0(pItem);
    int nSize = WriteItem(pItem, aBuffer, sizeof(aBuffer));
    ItemPlace_14032B810 tPlace;
    sub_0000000140279650(pGame->nItemsTxtVersion, aBuffer, nSize, 1, &tPlace, 0x69);
    int nUsed;
    D2UnitStrc* pCopy = sub_000000014032B810(pGame, pRoom, aBuffer, nSize, 0, &tPlace, &nUsed, 0x69);
    if (!pCopy)
        return nullptr;
    unsigned char* pData = aBuffer + nUsed;
    nSize -= nUsed;
    SetItemFlag(pCopy, 0x80000, true);
    SetItemFlag(pCopy, 0x2000, false);
    const int nSocketed = tPlace.nSocketed;
    for (int i = 0; i < nSocketed; ++i)
    {
        sub_0000000140279650(pGame->nItemsTxtVersion, pData, nSize, 1, &tPlace, 0x69);
        D2UnitStrc* pSocketed = sub_000000014032B810(pGame, nullptr, pData, nSize, 0, &tPlace, &nUsed, 0x69);
        if (!pSocketed)
            return nullptr;
        pData += nUsed;
        nSize -= nUsed;
        UNITS_ChangeAnimMode(pSocketed, 4);
        D2_ASSERT(sub_000000014031CF90(pGame, pCopy, pSocketed->dwUnitId, pCopy->dwUnitId, 2));
        SetItemFlag(pSocketed, 0x80000, true);
        SetItemFlag(pSocketed, 0x2000, false);
    }
    SetItemFlag(pItem, 0x8000000, true);
    sub_000000014032EB40(pGame, pCopy);
    sub_000000014032EC20(pGame, pCopy);
    return pCopy;
}
