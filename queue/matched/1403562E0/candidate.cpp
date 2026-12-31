#include <cstring>

struct D2GameStrc;
struct D2InventoryStrc;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;
    };
};
// What a save holds of a corpse before its items.
struct CorpseHeader
{
    unsigned int unk0x00;                   // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
};

void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
int sub_00000001402C8D70(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pInventory, unsigned char* pBuffer, int nSize, int bUnused, int nVersion);   // 0x00000001402C8D70

inline D2DynamicPathStrc* GetPath(const D2UnitStrc* pUnit)
{
    return pUnit->pDynamicPath;
}
inline int PATH_GetY2(const D2DynamicPathStrc* pPath)
{
    return pPath ? pPath->wPosY : 0;
}
inline int PATH_GetY(const D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return 0;
    return pPath->wPosY;
}

inline int UNITS_GetXPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (GetPath(pUnit))
            return GetPath(pUnit)->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        return PATH_GetY2(GetPath(pUnit));
    }
}

inline void Set(CorpseHeader* pHeader, int nX, int nY)
{
    pHeader->nX = nX;
    pHeader->nY = nY;
}
inline void SetX(CorpseHeader* pHeader, int nX) { pHeader->nX = nX; }
inline void SetY(CorpseHeader* pHeader, int nY) { pHeader->nY = nY; }

inline int WriteItems(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char** ppBuffer, unsigned char* pEnd, int bUnused, int nVersion, int nReserved)
{
    unsigned char* pCurrent = *ppBuffer;
    int nSize = static_cast<int>(pEnd - pCurrent);
    if (nSize < nReserved)
        return 0;
    void* pInventory = sub_0000000140236970(pUnit);
    nSize -= nReserved;
    const int nWritten = sub_00000001402C8D70(pGame, pUnit, pInventory, pCurrent, nSize, 0, nVersion);
    if (nWritten < 0)
        return 4;
    *ppBuffer = pCurrent + nWritten;
    return 0;
}

// Writes a player's corpse into a save: how many there are, where it lies, and its items.
// 0x00000001403562E0
int sub_00000001403562E0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pCorpse, unsigned char** ppBuffer, unsigned char* pEnd, int bUnused, int nVersion, int nReserved)
{
    unsigned char* pCurrent = *ppBuffer;
    unsigned short nCorpses = pCorpse ? 1 : 0;
    if (pCurrent + 4 > pEnd)
        return 1;
    *reinterpret_cast<unsigned short*>(pCurrent) = 0x4D4A;
    pCurrent += 2;
    *reinterpret_cast<unsigned short*>(pCurrent) = nCorpses;
    pCurrent += 2;
    if (pCorpse)
    {
        if (pCurrent + sizeof(CorpseHeader) > pEnd)
            return 1;
        CorpseHeader tHeader;
        SetX(&tHeader, UNITS_GetXPosition(pCorpse));
        SetY(&tHeader, UNITS_GetYPosition(pCorpse));
        memcpy(pCurrent, &tHeader, sizeof(tHeader));
        pCurrent += sizeof(tHeader);
        const int nResult = WriteItems(pGame, pCorpse, &pCurrent, pEnd, bUnused, nVersion, nReserved);
        if (nResult)
            return nResult;
    }
    *ppBuffer = pCurrent;
    return 0;
}
