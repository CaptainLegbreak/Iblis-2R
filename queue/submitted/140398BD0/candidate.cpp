#include "D2Assert.h"
#include <new>
#include <cstring>
#include <algorithm>

struct D2UnitStrc;
struct D2LevelRecordStrc { char pad00[0x1F8]; int nLevelId; };
struct D2DrlgRoomStrc { char pad00[0x90]; D2LevelRecordStrc* pLevel; };
struct D2ActiveRoomStrc { char pad00[0x18]; D2DrlgRoomStrc* pDrlgRoom; };
struct Point { int x, y; };
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2MissileDataStrc { char pad00[0xC]; short nSkillId, nSkillLevel; };
struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; char pad08[0x18]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char pad08[8]; int dwPosX; int dwPosY; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;
    int nMode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
    char pad40[0xA8];
    int nOwnerType, nOwnerId;
    char padF0[0x38];
    unsigned int secondaryFlags;
    int dwOwnerGUID;
};
struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    int nLoops;                 // 0x44
    char pad48[0x14];
    int nRange;                // 0x5C
    char pad60[8];
    int castId;                 // 0x68
    char pad6C[4];
    int nInitFunc;              // 0x70
    int nInitArg;               // 0x74
    char pad78[0xC];
    char pad84[0x14];
};


D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x00000001403AEEA0
void sub_00000001403A1210(D2UnitStrc* pUnit, D2UnitStrc** ppMissiles, unsigned char nCount, D2UnitStrc* pSource, D2UnitStrc* pTarget, unsigned short nSourceArg);   // 0x00000001403A1210
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
int sub_0000000140265650(D2ActiveRoomStrc* pRoom, const Point* pFrom, const Point* pTo, unsigned int nMask);   // 0x0000000140265650

__forceinline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline unsigned int UNITS_GetCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

inline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillId;
}

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}


__forceinline D2ActiveRoomStrc* UNITS_GetPathRoom(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->pRoom;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->pRoom;
        return nullptr;
    }
}

inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    switch (pRoom->pDrlgRoom->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}

// Fills the disc around the missile with sub-missiles, five to a packet, skipping blocked tiles and towns.
// 0x0000000140398BD0
void sub_0000000140398BD0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nRadius, int nSubMissile, int nRange)
{
    if (!UNITS_GetRoom(pMissile))
        return;

    nRange = nRange < 0 ? 0 : nRange;

    D2MissileStrc tParams = {};
    tParams.dwFlags = 1;
    tParams.pOwner = SUNIT_GetOwner(pGame, pMissile);
    tParams.nSkill = MISSILE_GetSkill(pMissile);
    tParams.nSkillLevel = MISSILE_GetLevel(pMissile);
    tParams.castId = UNITS_GetCastId(pMissile);
    tParams.nMissile = nSubMissile;
    if (nRange)
        tParams.dwFlags |= 0x8000;

    const Point tCenter = { UNITS_GetX(pMissile), UNITS_GetY(pMissile) };
    const int nRadiusSq = nRadius * nRadius;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);

    D2UnitStrc* aMissiles[5] = {};
    unsigned char nCount = 0;
    for (int nDX = -nRadius; nDX <= nRadius; ++nDX)
    {
        for (int nDY = -nRadius; nDY <= nRadius; ++nDY)
        {
            D2ActiveRoomStrc* pRoom = UNITS_GetPathRoom(pMissile);
            if (pRoom && nDY * nDY + nDX * nDX <= nRadiusSq)
            {
                const int nX = nDX + tCenter.x;
                const int nY = tCenter.y + nDY;
                const Point tFrom = { nX, nY };
                const Point tTo = { nX + nDX, nY + nDY };
                if (!sub_0000000140265650(pRoom, &tFrom, &tTo, 4))
                {
                    D2ActiveRoomStrc* pSpawnRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetPathRoom(pMissile), nX, nY);
                    if (pSpawnRoom && !DUNGEON_IsRoomInTown(pSpawnRoom))
                    {
                        tParams.nX = nX;
                        tParams.nY = nY;
                        if (nRange)
                            tParams.nRange = nRange;
                        aMissiles[nCount] = Create(pGame, &tParams);
                        if (aMissiles[nCount])
                            ++nCount;
                    }
                }
            }
            if (nCount == 5)
            {
                sub_00000001403A1210(pOwner, aMissiles, nCount, nullptr, nullptr, 0);
                nCount = 0;
            }
        }
    }
    if (nCount)
        sub_00000001403A1210(pOwner, aMissiles, nCount, nullptr, nullptr, 0);
}
