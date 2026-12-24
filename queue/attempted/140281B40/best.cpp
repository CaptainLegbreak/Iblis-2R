#include <algorithm>
#include <cstring>
#include "D2Assert.h"

extern "C" int abs(int);
#pragma intrinsic(abs)

struct D2UnitStrc;

struct D2DynamicPathStrc
{
    unsigned short unknown0;
    unsigned short nX;
    unsigned short unknown4;
    unsigned short nY;
};

struct D2StaticPathStrc
{
    void* pRoom;
    char unknown[8];
    int nX;
    int nY;
};

struct D2DrlgCoordsStrc
{
    int nSubtileX;
    int nSubtileY;
    int nSubtileWidth;
    int nSubtileHeight;
};

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;                  // 0x00
    char _unk0x08[0x38];
    int nNumRooms;                                  // 0x40
    char _unk0x44[0x3C];
    D2DrlgCoordsStrc tCoords;                       // 0x80
    char _unk0x90[0x18];
    D2UnitStrc* pUnitFirst;                         // 0xA8
};

struct D2UnitStrc
{
    int dwUnitType;                                 // 0x00
    int dwClassId;                                  // 0x04
    char unknown08[4];
    int dwAnimMode;                                 // 0x0C
    char unknown10[0x28];
    union
    {
        D2DynamicPathStrc* pDynamicPath;            // 0x38
        D2StaticPathStrc* pStaticPath;
    };
    char gap40[0x120];
    D2UnitStrc* pRoomNext;                          // 0x160
    char gap168[0x10];
    int cachedType;                                 // 0x178
    int cachedClass;                                // 0x17C
    int cachedSizeX;                                // 0x180
    int cachedSizeY;                                // 0x184
};

int sub_0000000140237600(D2UnitStrc* pUnit);   // 0x0000000140237600
int sub_00000001402376B0(D2UnitStrc* pUnit);   // 0x00000001402376B0

inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

inline int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedClass != pUnit->dwClassId)
    {
        pUnit->cachedClass = pUnit->dwClassId;
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->cachedSizeX = sub_0000000140237600(pUnit);
        pUnit->cachedSizeY = sub_00000001402376B0(pUnit);
    }
    return pUnit->cachedSizeX;
}

inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    if (!pRoom)
    {
        pCoords->nSubtileX = 0;
        pCoords->nSubtileY = 0;
        pCoords->nSubtileWidth = 0;
        pCoords->nSubtileHeight = 0;
    }
    else
    {
        *pCoords = pRoom->tCoords;
    }
}

inline D2UnitStrc* ROOM_GetFirstUnit(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return pRoom->pUnitFirst;
}

// Whether the search mask accepts this unit: players and monsters that are dying or dead never match.
inline int UnitMatchesMask(D2UnitStrc* pUnit, unsigned int nMask)
{
    int nType = pUnit->dwUnitType;
    int nMode = pUnit->dwAnimMode;
    switch (nType)
    {
    case 0:
        if (nMode == 0 || nMode == 0x11)
            return 0;
        return (nMask >> 7) & 1;
    case 1:
        if (nMode == 0 || nMode == 0xC)
            return 0;
        return (nMask >> 8) & 1;
    case 2:
        return (nMask >> 10) & 1;
    case 3:
        return (nMask >> 6) & 1;
    case 4:
        return (nMask >> 9) & 1;
    }
    return 0;
}

typedef int (*UnitCallback_140281B40)(unsigned char nVersion, D2UnitStrc* pUnit, void* pArg);

// Returns the first unit in the room's neighbourhood that the mask accepts, that overlaps a footprint of the given
// size (1 to 3) at the position, and that the callback accepts.
// 0x0000000140281B40
D2UnitStrc* sub_0000000140281B40(unsigned char nVersion, D2ActiveRoomStrc* pRoom, int nX, int nY, UnitCallback_140281B40 pfnCallback, void* pArg, int nSize, unsigned int nMask)
{
    if (!pRoom || nSize < 1 || nSize > 3)
        return nullptr;

    int nRooms = pRoom->nNumRooms;
    int nPattern = 3 * nSize;
    D2ActiveRoomStrc** ppRooms = pRoom->ppRoomList;
    for (int i = 0; i < nRooms; ++i, ++ppRooms)
    {
        D2ActiveRoomStrc* pNear = *ppRooms;
        D2DrlgCoordsStrc tCoords;
        DUNGEON_GetRoomCoordinates(pNear, &tCoords);
        if (nX + 2 < tCoords.nSubtileX && nX - 2 > tCoords.nSubtileX + tCoords.nSubtileWidth)
            continue;
        if (nY + 2 < tCoords.nSubtileY && nY - 2 > tCoords.nSubtileY + tCoords.nSubtileHeight)
            continue;

        for (D2UnitStrc* pUnit = ROOM_GetFirstUnit(pNear); pUnit; pUnit = pUnit->pRoomNext)
        {
            if (!UnitMatchesMask(pUnit, nMask))
                continue;

            int nUnitSize = UNITS_GetUnitSizeX(pUnit);
            nUnitSize = nUnitSize < 3 ? nUnitSize : 3;
            if (nUnitSize <= 0)
                continue;

            int nUnitX = UNITS_GetX(pUnit);
            int nUnitY = UNITS_GetY(pUnit);
            int bHit = 0;
            switch (nPattern + nUnitSize - 4)
            {
            case 0:
                bHit = nX == nUnitX && nY == nUnitY;
                break;
            case 1:
            case 3:
                bHit = abs(nX - nUnitX) + abs(nY - nUnitY) <= 1;
                break;
            case 2:
            case 6:
                bHit = nX >= nUnitX - 1 && nX <= nUnitX + 1 && nY >= nUnitY - 1 && nY <= nUnitY + 1;
                break;
            case 4:
                bHit = abs(nX - nUnitX) + abs(nY - nUnitY) <= 2;
                break;
            case 5:
            case 7:
            {
                int nDistanceX = abs(nX - nUnitX);
                int nDistanceY = abs(nY - nUnitY);
                bHit = (nDistanceX <= 2 && nDistanceY <= 1) || (nDistanceY <= 2 && nDistanceX <= 1);
                break;
            }
            case 8:
                bHit = nX >= nUnitX - 2 && nX <= nUnitX + 2 && nY >= nUnitY - 2 && nY <= nUnitY + 2;
                break;
            }

            if (bHit && pfnCallback(nVersion, pUnit, pArg))
                return pUnit;
        }
    }
    return nullptr;
}
