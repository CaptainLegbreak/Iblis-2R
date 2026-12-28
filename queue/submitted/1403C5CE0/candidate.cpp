#include "D2Assert.h"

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
};

struct D2TradeOfferStrc
{
    unsigned char nHeader;                  // 0x00
    int nPlayerId;                          // 0x01
    int nTradeId;                           // 0x05
    int nGold;                              // 0x09
    unsigned char nItems;                   // 0x0D
    D2TradeItemStrc aItems[1];              // 0x0E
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

// Unpacks a client's trade offer from its bits into the buffer; false when the bits don't add up.
// 0x00000001403C5CE0
bool sub_00000001403C5CE0(D2GameStrc* pGame, const D2TradeMessageStrc* pMessage, D2TradeOfferStrc** ppOffer, Array_1400E8220* pBuffer)
{
    pBuffer->nCount = 0;
    BitReader_1400E1060 tReader;
    const unsigned long long nBytes = pMessage->nSize;
    BITMANIP_Initialize(&tReader, pMessage->aData, nBytes);
    unsigned long long nBits = nBytes * 8;
    if (nBits < 0x66)
        return false;
    const int nPlayerId = sub_000000014075C540(&tReader, 32);
    const int nTradeId = sub_000000014075C540(&tReader, 32);
    const int nGold = sub_000000014075C540(&tReader, 32);
    const unsigned char nItems = (unsigned char)sub_000000014075C540(&tReader, 6);
    nBits -= 0x66;
    unsigned long long nSize = sizeof(D2TradeOfferStrc);
    if (nItems)
        nSize += (nItems - 1) * sizeof(D2TradeItemStrc);
    sub_0000000140121390(pBuffer, nSize);
    *ppOffer = reinterpret_cast<D2TradeOfferStrc*>(pBuffer->pData);
    (*ppOffer)->nHeader = pMessage->nHeader;
    (*ppOffer)->nPlayerId = nPlayerId;
    (*ppOffer)->nTradeId = nTradeId;
    (*ppOffer)->nGold = nGold;
    (*ppOffer)->nItems = nItems;
    D2TradeItemStrc* pItems = (*ppOffer)->aItems;
    for (unsigned char i = 0; i < nItems; ++i)
    {
        if (nBits < 0x2F)
            return false;
        D2TradeItemStrc* pItem = &pItems[i];
        const int nItemId = sub_000000014075C540(&tReader, 32);
        pItem->nItemId = nItemId;
        const unsigned int nMode = sub_000000014075C540(&tReader, 2);
        pItem->nClassId = sub_00000001403C5820(SUNIT_GetServerUnit(pGame, 4, nItemId), nMode);
        pItem->dwFlags = PLRTRADE_GetItemFlags(sub_000000014075C540(&tReader, 5));
        pItem->nX = (unsigned short)sub_000000014075C540(&tReader, 4);
        pItem->nY = (unsigned short)sub_000000014075C540(&tReader, 4);
        nBits -= 0x2F;
    }
    if (nBits >= 8)
        return false;
    if (nBits > 0 && sub_000000014075C540(&tReader, nBits))
        return false;
    return true;
}
