#include <cstring>
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;

struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};

struct D2DrlgLevelStrc
{
    char _unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char _unk0x08[0x18 - 0x08];
    D2DrlgRoomStrc* data;              // 0x18
    char _unk0x20[0x40 - 0x20];
    unsigned int nNumRooms;                 // 0x40
    char _unk0x44[0x80 - 0x44];
    D2DrlgCoordsStrc tCoords;               // 0x80
    char _unk0xA0[0xA8 - 0xA0];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};

struct D2DynamicPathStrc
{
    char _unk0x00[0x02];
    unsigned short nX;                      // 0x02
    char _unk0x04[0x02];
    unsigned short nY;                      // 0x06
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nUnitX;                           // 0x10
    int nUnitY;                           // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x38 - 0x08];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x160 - 0x40];
    D2UnitStrc* pRoomNext;                  // 0x160
    char _unk0x168[0x1BD - 0x168];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2AuraPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};

struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    int nTargets;                           // 0x10
    void* pArgs;                            // 0x18
};

struct Record_14006CAE0
{
    char _unk0x00[0x3F];
    unsigned char nFlags3F;                 // 0x3F
};

typedef int (*AURACALLBACK)(D2AuraCallbackStrc* pCallback, D2UnitStrc* pTarget);

Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
int sub_00000001403AC7D0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, const D2AuraPositionStrc* pPosition, unsigned int nAuraFilter);   // 0x00000001403AC7D0
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline int UNITS_GetUnitXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nUnitX;
    default:
        if (pUnit->pDynamicPath)
        {
            return pUnit->pDynamicPath->nX;
        }
        return 0;
    }
}

__forceinline int UNITS_GetUnitYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nUnitY;
    default:
        if (pUnit->pDynamicPath)
        {
            return pUnit->pDynamicPath->nY;
        }
        return 0;
    }
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom->data->pLevel->nLevelId;
}

inline int DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    }
    return 0;
}

inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
    {
        return 0;
    }
    return DUNGEON_IsTownLevelId(DUNGEON_GetLevelIdFromRoom(pRoom));
}

inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(D2DrlgCoordsStrc));
        return;
    }

    *pCoords = pRoom->tCoords;
}

inline int SKILLS_IsInRangeY(int nY, int nDistance, const D2DrlgCoordsStrc& drlgCoords)
{
    return nY + nDistance >= drlgCoords.nSubtileY || nY - nDistance <= drlgCoords.nSubtileY + drlgCoords.nSubtileHeight;
}

inline int SKILLS_IsRoomInRange(D2ActiveRoomStrc* pRoom, int nX, int nY, int nDistance)
{
    D2DrlgCoordsStrc drlgCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &drlgCoords);
    if (nX + nDistance >= drlgCoords.nSubtileX)
    {
        return SKILLS_IsInRangeY(nY, nDistance, drlgCoords);
    }
    if (nX - nDistance <= drlgCoords.nSubtileX + drlgCoords.nSubtileWidth)
    {
        return SKILLS_IsInRangeY(nY, nDistance, drlgCoords);
    }
    return 0;
}

inline int PATH_ComputeSquaredDistance(int nX1, int nY1, int nX2, int nY2)
{
    const int nDX = nX2 - nX1;
    const int nDY = nY2 - nY1;
    return nDX * nDX + nDY * nDY;
}

inline int MONSTERS_IsFlagged(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
    {
        Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nDataSet, pUnit->dwClassId);
        if (pRecord)
        {
            return pRecord->nFlags3F & 8;
        }
    }
    return 0;
}

// Calls the callback for every unit an aura at a place reaches.
// After Iblis-Codex's SKILLS_IterateAuraTargets.
// 0x00000001403ACFE0
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AuraPositionStrc tPosition, int nAuraRange, unsigned int nAuraFilter, AURACALLBACK pfCallback, void* pCallbackArgs, int bSkipFlagged, const char* szFile, int nLine)
{
    // non-original: something in the original read the caller's file and line here and the compiler dropped it; the read
    // frees their stack slots for the values kept across the loop
    int nSource = (szFile != nullptr) + (nLine != 0);
    nSource = 0;

    if (!pGame || !pUnit || !pfCallback || nAuraRange <= 0)
    {
        return;
    }

    D2ActiveRoomStrc* pCurrentRoom = tPosition.pRoom;
    if (!pCurrentRoom)
    {
        return;
    }

    if (!tPosition.nX || !tPosition.nY)
    {
        tPosition.nX = UNITS_GetUnitXPosition(pUnit);
        tPosition.nY = UNITS_GetUnitYPosition(pUnit);
    }

    if (!nAuraFilter)
    {
        nAuraFilter = 0x583;
    }

    D2AuraCallbackStrc tCallback;
    tCallback.pGame = pGame;
    tCallback.pOwner = pUnit;
    tCallback.nTargets = 0;
    tCallback.pArgs = pCallbackArgs;
    const unsigned int nNumRooms = pCurrentRoom->nNumRooms;
    D2ActiveRoomStrc** ppRoomList = pCurrentRoom->ppRoomList;
    const int nAuraRangeSq = nAuraRange * nAuraRange;
    for (unsigned int i = 0; i < nNumRooms; ++i)
    {
        const unsigned int nIndex = i;
        if ((nAuraFilter & 0x2000) && DUNGEON_IsRoomInTown(ppRoomList[nIndex]))
        {
            continue;
        }

        if (SKILLS_IsRoomInRange(ppRoomList[nIndex], tPosition.nX, tPosition.nY, nAuraRange))
        {
            const int nY = tPosition.nY;
            const int nX = tPosition.nX;
            D2_ASSERT(ppRoomList[nIndex]);
            D2UnitStrc* pTarget = ppRoomList[nIndex]->pUnitFirst;
            while (pTarget)
            {
                D2UnitStrc* pNext = pTarget->pRoomNext;
                if (pTarget != pUnit && nAuraRangeSq >= PATH_ComputeSquaredDistance(nX, nY, UNITS_GetUnitXPosition(pTarget), UNITS_GetUnitYPosition(pTarget))
                    && sub_00000001403AC7D0(pUnit, pTarget, &tPosition, nAuraFilter) && (!bSkipFlagged || !MONSTERS_IsFlagged(pTarget)))
                {
                    if (pfCallback(&tCallback, pTarget))
                    {
                        ++tCallback.nTargets;
                    }
                }
                pTarget = pNext;
            }
        }
    }
}
