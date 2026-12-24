#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct ItemData_1402E24B0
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
    ItemData_1402E24B0* pItemData;   // 0x10
};

struct D2GameStrc
{
    unsigned char aUnk00[0x106];
    unsigned char nItemsTxtVersion;  // 0x106
};

// Which item to make, and where.
struct ItemPlace_1402E24B0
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

struct BitWriter_1402E55D0
{
    void* pData;                     // 0x00
    unsigned long long nBitCount;    // 0x08
    unsigned long long nBytePos;     // 0x10
    unsigned long long nBitPos;      // 0x18
    int nError;                      // 0x20
};

extern void* g_00000001416455D0[];   // 0x00000001416455D0
struct Callback_1402E55D0
{
    void** pVtbl;
};

int sub_00000001402359F0(D2UnitStrc* pItem, BitWriter_1402E55D0* pWriter, int nA, int nB, int nC, Callback_1402E55D0* pCallback);   // 0x00000001402359F0
int sub_00000001402328B0(unsigned char nVersion, const void* pData, unsigned long long nSize, int bSave, ItemPlace_1402E24B0* pPlace,
                         int nVersionSaved);   // 0x00000001402328B0
D2UnitStrc* sub_00000001402E24B0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const void* pData, int nSize, int nError,
                                 const ItemPlace_1402E24B0* pPlace, int* pBytesUsed, int nVersion);   // 0x00000001402E24B0
D2ActiveRoomStrc* sub_0000000140237CA0(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
int sub_00000001402D3520(D2GameStrc* pGame, D2UnitStrc* pItem, int nSocketedId, int nItemId, int nMode);   // 0x00000001402D3520
void sub_00000001402E58A0(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E58A0
void sub_00000001402E5980(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E5980

inline ItemData_1402E24B0* GetItemData(D2UnitStrc* pItem)
{
    ItemData_1402E24B0* pData = nullptr;
    if (pItem && pItem->dwUnitType == 4)
        pData = pItem->pItemData;
    return pData;
}

inline void SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, bool bSet)
{
    ItemData_1402E24B0* pData = GetItemData(pItem);
    if (pData)
    {
        if (bSet)
            pData->dwFlags |= dwFlag;
        else
            pData->dwFlags &= ~dwFlag;
    }
}

inline int GetBytesUsed(const BitWriter_1402E55D0* pWriter)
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
    BitWriter_1402E55D0 tWriter = {pBuffer, nSize * 8, 0, 0, 0};
    Callback_1402E55D0 tCallback = {g_00000001416455D0};
    sub_00000001402359F0(pItem, &tWriter, 1, 1, 0, &tCallback);
    return GetBytesUsed(&tWriter);
}

// Makes a copy of an item, with the items in its sockets, by writing it in its packed form and reading that back.
// 0x00000001402E55D0
D2UnitStrc* sub_00000001402E55D0(D2GameStrc* pGame, D2UnitStrc* pItem)
{
    unsigned char aBuffer[0x400];
    D2ActiveRoomStrc* pRoom = sub_0000000140237CA0(pItem);
    int nSize = WriteItem(pItem, aBuffer, sizeof(aBuffer));
    ItemPlace_1402E24B0 tPlace;
    sub_00000001402328B0(pGame->nItemsTxtVersion, aBuffer, nSize, 1, &tPlace, 0x69);
    int nUsed;
    D2UnitStrc* pCopy = sub_00000001402E24B0(pGame, pRoom, aBuffer, nSize, 0, &tPlace, &nUsed, 0x69);
    if (!pCopy)
        return nullptr;
    unsigned char* pData = aBuffer + nUsed;
    nSize -= nUsed;
    SetItemFlag(pCopy, 0x80000, true);
    SetItemFlag(pCopy, 0x2000, false);
    const int nSocketed = tPlace.nSocketed;
    for (int i = 0; i < nSocketed; ++i)
    {
        sub_00000001402328B0(pGame->nItemsTxtVersion, pData, nSize, 1, &tPlace, 0x69);
        D2UnitStrc* pSocketed = sub_00000001402E24B0(pGame, nullptr, pData, nSize, 0, &tPlace, &nUsed, 0x69);
        if (!pSocketed)
            return nullptr;
        pData += nUsed;
        nSize -= nUsed;
        UNITS_ChangeAnimMode(pSocketed, 4);
        D2_ASSERT(sub_00000001402D3520(pGame, pCopy, pSocketed->dwUnitId, pCopy->dwUnitId, 2));
        SetItemFlag(pSocketed, 0x80000, true);
        SetItemFlag(pSocketed, 0x2000, false);
    }
    SetItemFlag(pItem, 0x8000000, true);
    sub_00000001402E58A0(pGame, pCopy);
    sub_00000001402E5980(pGame, pCopy);
    return pCopy;
}
