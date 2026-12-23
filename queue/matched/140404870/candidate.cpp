#include "D2Assert.h"
#include <algorithm>

#include <math.h>
extern "C" float __cdecl ceilf(float _X);   // 0x00000001415A72F8

struct D2ActiveRoomStrc;
struct Coord_14028D740 { unsigned short X, Y; };
struct D2StaticPathStrc { char pad00[0x10]; int nX, nY; };
struct D2UnitStrc;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX, wX, wOffsetY, wY;
    char pad08[0x18];
    D2ActiveRoomStrc* pRoom;
    char pad28[0x20];
    unsigned dwFlags;
    char pad4C[0xC];
    int nMissilePattern;
    char pad5C[0xC];
    unsigned short nCollided;
    char pad6A[6];
    D2UnitStrc* pTargetUnit;
    int nTargetType;
    unsigned nTargetId;
    char pad80[0x20];
    int bCollisionValid;
    char padA4[0x15C];
    int nPoints;
    Coord_14028D740 tFirstPoint;
};
struct D2MissileDataStrc { char pad00[0xA]; short nActivateFrame; char pad0C[4]; short nTotalFrames; char pad12[2]; float fMilliseconds; char pad18[0x18]; int nFlags30; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    int mode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };
    char pad40[0xA8];
    int nOwnerType, nOwnerId;
    char padF0[0x34];
    unsigned dwFlagEx, secondaryFlags;
    char pad12C[0x4C];
    int cachedType;
    unsigned cachedKind;
    int width, height;
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct Record_1400DD730 { char pad00[0x26]; unsigned char nMissileFlags26; char pad27[0x136]; unsigned char nRate15D; };

struct D2MissileUnitFindArgStrc
{
    D2GameStrc* pGame;
    D2UnitStrc* pMissile;
    D2UnitStrc* pOwner;
    Record_1400DD730* pMissilesTxtRecord;
};
typedef int (*D2UnitFindCallback)(D2UnitStrc* pUnit, void* pArg);
struct D2MissileCollisionModeStrc
{
    D2UnitFindCallback pfUnitFindCallback;
    int nCollisionMask;
};
extern D2MissileCollisionModeStrc g_0000000141999250[];   // 0x0000000141999250

Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_000000014027E550(D2UnitStrc* pUnit);   // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc* pUnit);   // 0x000000014027E600
unsigned short sub_00000001402AC370(D2ActiveRoomStrc* pRoom, int nX, int nY, int nKind, int nMask);   // 0x00000001402AC370
D2UnitStrc* sub_00000001402CB030(unsigned char nVersion, D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitFindCallback pfCallback, void* pArg, int nSize, int nFlags);   // 0x00000001402CB030
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nGUID);   // 0x00000001403772D0
int sub_0000000140378850(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378850
D2UnitStrc* sub_00000001403F1590(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001403F1590
int sub_0000000140404DA0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, int bExpire);   // 0x0000000140404DA0
// iblis: differs its result is this function's result

inline unsigned MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwClassId;
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (pData)
            return (int)ceilf(pData->fMilliseconds / 40.0f);
    }
    return 0;
}

inline void MISSILE_SetCurrentFrame(D2UnitStrc* pUnit, int nFrame)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (pData)
            pData->fMilliseconds = (float)(40 * nFrame);
    }
}

inline int MISSILE_GetActivateFrame(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (pData)
            return pData->nActivateFrame;
    }
    return 0;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return !(pUnit->secondaryFlags & 0x400) ? nullptr : sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline unsigned short PATH_GetCollidedWithMask(D2DynamicPathStrc* pPath)
{
    if (!pPath->bCollisionValid)
        pPath->nCollided = sub_00000001402AC370(pPath->pRoom, pPath->wX, pPath->wY, pPath->nMissilePattern, 0x7FFF);
    return pPath->nCollided;
}

inline int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != (unsigned)pUnit->dwClassId)
    {
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->width = sub_000000014027E550(pUnit);
        pUnit->height = sub_000000014027E600(pUnit);
    }
    return pUnit->width;
}

inline int PATH_GetSavedSteps(D2DynamicPathStrc* pPath, Coord_14028D740** ppPoints)
{
    D2_ASSERT(pPath->dwFlags & 0x20000);
    *ppPoints = &pPath->tFirstPoint;
    return pPath->nPoints;
}

__forceinline int PATH_HasEnteredNewSubtile(D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return 0;
    return pPath->dwFlags & 8;
}

__forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wX;
        return 0;
    }
}

__forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wY;
        return 0;
    }
}

void sub_000000014026B2A0(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nUnused, int bFlag);   // 0x000000014026B2A0
// iblis: differs Path and Unit are the dynamic path and the unit under their names in Structs.h
int HandleCollision(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001403F17D0
// iblis: differs its submitted definition (MISSMODE_HandleMissileCollision) takes the game and the missile and returns int

__forceinline int* MISSILE_GetFlags(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (pData)
            return &pData->nFlags30;
    }
    return nullptr;
}

__forceinline int MISSILE_GetRemainingFrames(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nTotalFrames - (int)ceilf(pData->fMilliseconds / 40.0f);
}

__forceinline void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pTarget)
{
    pPath->pTargetUnit = pTarget;
    pPath->nTargetType = pTarget->dwUnitType;
    pPath->nTargetId = pTarget->dwUnitId;
}

// A missile with flag 4 turns toward its owner every Rate frames, then collides as usual.
// 0x0000000140404870
int sub_0000000140404870(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    int* pFlags = MISSILE_GetFlags(pMissile);
    if (pFlags && (*pFlags & 4))
    {
        D2DynamicPathStrc* pPath = pMissile->pDynamicPath;
        if (pPath)
        {
            D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
            if (pOwner)
            {
                Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(pGame->nVersion, pMissile->dwClassId);
                const unsigned int nRate = std::max(pMissilesTxtRecord ? (unsigned int)pMissilesTxtRecord->nRate15D : 1u, 1u);
                if (!(MISSILE_GetRemainingFrames(pMissile) % (int)nRate))
                {
                    PATH_SetTargetUnit(pPath, pOwner);
                    sub_000000014026B2A0(pPath, pMissile, 0, 1);
                }
            }
        }
    }
    return HandleCollision(pGame, pMissile);
}
