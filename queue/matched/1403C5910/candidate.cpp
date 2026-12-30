#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x14C];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2GameStrc
{
    char p0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct BitReader_1400E1060
{
    const void* pData;                      // 0x00
    long long nBitCount;           // 0x08
    long long nBitPos;                      // 0x10
    long long nCache;                       // 0x18
    int nCacheBits;                         // 0x20
};

struct Array_1400E8220
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

#pragma pack(push, 1)
struct D2TradeMessageStrc
{
    unsigned char nHeader;                  // 0x00
    unsigned short nSize;                   // 0x01
    unsigned char aData[1];                 // 0x03
};

struct D2TradeItemStrc
{
    int nItemId;                            // 0x00
    unsigned int dwFlags;                   // 0x04
    int nClassId;                           // 0x08
    unsigned short nX;                      // 0x0C
    unsigned short nY;                      // 0x0E
    int nUnk10;                             // 0x10
    unsigned char nKind;                    // 0x14
    int nUnk15;                             // 0x15
};

struct D2TradePlaceStrc
{
    int nItemId;                            // 0x00
    unsigned char nPlace;                   // 0x04
    unsigned char nBodyLoc;                 // 0x05
    unsigned char nPage;                    // 0x06
    unsigned char nX;                       // 0x07
    unsigned char nY;                       // 0x08
};

struct D2TradeRequestStrc
{
    unsigned char nHeader;                  // 0x00
    int nPlayerId;                          // 0x01
    int nTradeId;                           // 0x05
    unsigned char b09;                      // 0x09
    unsigned char b0A;                      // 0x0A
    unsigned char b0B;                      // 0x0B
    unsigned char nItems;                   // 0x0C
    unsigned char nPlaces;                  // 0x0D
};
#pragma pack(pop)

unsigned int sub_000000014075C540(BitReader_1400E1060* pReader, unsigned long long nBits);   // 0x000000014075C540
// iblis: differs called with this source file's own structures
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390
int sub_00000001403C5820(D2UnitStrc* pItem, unsigned int nMode);   // 0x00000001403C5820
// iblis: differs called with this source file's own structures

static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// Defined here because the original keeps values in registers across the call: the link knew the callee leaves it alone.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline void BITMANIP_Initialize(BitReader_1400E1060* pReader, const void* pData, unsigned long long nSize)
{
    pReader->pData = pData;
    pReader->nBitCount = nSize * 8;
    pReader->nBitPos = 0;
    pReader->nCache = 0;
    pReader->nCacheBits = 0;
}

// The item flags of an offered item, from the five bits that a client sends.
inline unsigned int PLRTRADE_GetItemFlags(unsigned int nBits)
{
    unsigned int dwFlags = 0;
    dwFlags |= (nBits & 1) ? 0x1000000 : 0;
    dwFlags |= (nBits & 2) ? 0x100 : 0;
    dwFlags |= (nBits & 4) ? 0x10 : 0;
    dwFlags |= (nBits & 8) ? 0x800 : 0;
    dwFlags |= (nBits & 0x10) ? 0x4000000 : 0;
    return dwFlags;
}

inline unsigned char PLRTRADE_GetPlace(unsigned int nBits)
{
    switch (nBits)
    {
    case 0:
        return 0;
    case 1:
        return 2;
    case 2:
        return 1;
    case 3:
        return 4;
    }
    return 7;
}

// Unpacks a client's trade request, the items and their new places, from its bits into the buffer; false when the bits don't add up.
// 0x00000001403C5910
bool sub_00000001403C5910(D2GameStrc* pGame, const D2TradeMessageStrc* pMessage, D2TradeRequestStrc** ppRequest, Array_1400E8220* pBuffer)
{
    pBuffer->nCount = 0;
    const unsigned long long nBytes = pMessage->nSize;
    BitReader_1400E1060 tReader;
    BITMANIP_Initialize(&tReader, pMessage->aData, nBytes);
    unsigned long long nBits = nBytes * 8;
    if (nBits < 0x4F)
        return false;
    const int nPlayerId = sub_000000014075C540(&tReader, 32);
    const int nTradeId = sub_000000014075C540(&tReader, 32);
    const unsigned int n09 = sub_000000014075C540(&tReader, 1);
    const unsigned int n0A = sub_000000014075C540(&tReader, 1);
    const unsigned int n0B = sub_000000014075C540(&tReader, 1);
    const unsigned char nItems = (unsigned char)sub_000000014075C540(&tReader, 6);
    const unsigned char nPlaces = (unsigned char)sub_000000014075C540(&tReader, 6);
    nBits -= 0x4F;
    unsigned long long nSize = sizeof(D2TradeRequestStrc);
    if (nItems)
        nSize += nItems * sizeof(D2TradeItemStrc);
    if (nPlaces)
        nSize += nPlaces * sizeof(D2TradePlaceStrc);
    sub_0000000140121390(pBuffer, nSize);
    D2TradeRequestStrc* pRequest = reinterpret_cast<D2TradeRequestStrc*>(pBuffer->pData);
    const D2TradeRequestStrc tRequest = { pMessage->nHeader, nPlayerId, nTradeId, (unsigned char)n09, (unsigned char)n0A, (unsigned char)n0B, nItems, nPlaces };
    *ppRequest = pRequest;
    *pRequest = tRequest;
    D2TradeItemStrc* pItems = reinterpret_cast<D2TradeItemStrc*>(pRequest + 1);
    for (unsigned char i = 0; i < nItems; ++i)
    {
        D2TradeItemStrc* pItem = &pItems[i];
        if (nBits < 0x2F)
            return false;
        const int nItemId = sub_000000014075C540(&tReader, 32);
        pItem->nItemId = nItemId;
        const unsigned int nMode = sub_000000014075C540(&tReader, 2);
        pItem->nClassId = sub_00000001403C5820(SUNIT_GetServerUnit(pGame, 4, nItemId), nMode);
        const unsigned int dwFlags = pItem->dwFlags = PLRTRADE_GetItemFlags(sub_000000014075C540(&tReader, 5));
        pItem->nX = (unsigned short)sub_000000014075C540(&tReader, 4);
        pItem->nY = (unsigned short)sub_000000014075C540(&tReader, 4);
        nBits -= 0x2F;
        pItem->nUnk10 = -1;
        if (dwFlags & 0x800)
        {
            if (nBits < 3)
                return false;
            nBits -= 3;
            pItem->nKind = (unsigned char)sub_000000014075C540(&tReader, 3);
            if (pItem->nKind)
            {
                if (nBits < 32)
                    return false;
                pItem->nUnk15 = sub_000000014075C540(&tReader, 32);
                nBits -= 32;
            }
        }
    }
    D2TradePlaceStrc* pPlaces = reinterpret_cast<D2TradePlaceStrc*>(pItems + nItems);
    for (unsigned char i = 0; i < nPlaces; ++i)
    {
        D2TradePlaceStrc* pPlace = &pPlaces[i];
        if (nBits < 0x2A)
            return false;
        pPlace->nItemId = sub_000000014075C540(&tReader, 32);
        pPlace->nPlace = PLRTRADE_GetPlace(sub_000000014075C540(&tReader, 2));
        switch (pPlace->nPlace)
        {
        case 0:
            pPlace->nX = (unsigned char)sub_000000014075C540(&tReader, 4);
            pPlace->nY = (unsigned char)sub_000000014075C540(&tReader, 4);
            pPlace->nPage = 0;
            break;
        case 1:
            pPlace->nBodyLoc = (unsigned char)sub_000000014075C540(&tReader, 8);
            break;
        case 2:
            pPlace->nX = (unsigned char)sub_000000014075C540(&tReader, 8);
            break;
        default:
            return false;
        }
        nBits -= 0x2A;
    }
    if (nBits >= 8)
        return false;
    if (nBits > 0 && sub_000000014075C540(&tReader, nBits))
        return false;
    return true;
}
