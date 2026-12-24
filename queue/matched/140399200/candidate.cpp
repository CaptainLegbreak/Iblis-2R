#include "D2Assert.h"

#include <math.h>
extern "C" float __cdecl ceilf(float _X);   // 0x0000000141518C38

struct D2ActiveRoomStrc;
struct Coord_140246710 { unsigned short nX, nY; };
struct D2StaticPathStrc { char pad00[0x10]; int nX, nY; };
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
    char pad6A[0x36];
    int bCollisionValid;
    char padA4[0x15C];
    int nPoints;
    Coord_140246710 tFirstPoint;
};
struct D2MissileDataStrc { char pad00[0xA]; short nActivateFrame; char pad0C[8]; float fMilliseconds; };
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
struct Record_1400C5F30 { char pad00[0x26]; unsigned char nMissileFlags26; };

struct D2MissileUnitFindArgStrc
{
    D2GameStrc* pGame;
    D2UnitStrc* pMissile;
    D2UnitStrc* pOwner;
    Record_1400C5F30* pMissilesTxtRecord;
};
typedef int (*D2UnitFindCallback)(D2UnitStrc* pUnit, void* pArg);
struct D2MissileCollisionModeStrc
{
    D2UnitFindCallback pfUnitFindCallback;
    int nCollisionMask;
};
extern D2MissileCollisionModeStrc g_00000001418AA270[];   // 0x00000001418AA270

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_0000000140237600(D2UnitStrc* pUnit);   // 0x0000000140237600
int sub_00000001402376B0(D2UnitStrc* pUnit);   // 0x00000001402376B0
unsigned short sub_0000000140264600(D2ActiveRoomStrc* pRoom, int nX, int nY, int nKind, int nMask);   // 0x0000000140264600
D2UnitStrc* sub_0000000140281B40(unsigned char nVersion, D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitFindCallback pfCallback, void* pArg, int nSize, int nFlags);   // 0x0000000140281B40
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
int sub_000000014032D160(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D160
D2UnitStrc* sub_0000000140398FC0(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140398FC0
int sub_00000001403AC520(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, int bExpire);   // 0x00000001403AC520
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
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return (int)ceilf(pData->fMilliseconds / 40.0f);
}

inline void MISSILE_SetCurrentFrame(D2UnitStrc* pUnit, int nFrame)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData)
        pUnit->pMissileData->fMilliseconds = (float)(40 * nFrame);
}

inline int MISSILE_GetActivateFrame(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nActivateFrame;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return !(pUnit->secondaryFlags & 0x400) ? nullptr : sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline unsigned short PATH_GetCollidedWithMask(D2DynamicPathStrc* pPath)
{
    if (!pPath->bCollisionValid)
        pPath->nCollided = sub_0000000140264600(pPath->pRoom, pPath->wX, pPath->wY, pPath->nMissilePattern, 0x7FFF);
    return pPath->nCollided;
}

inline int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != (unsigned)pUnit->dwClassId)
    {
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->width = sub_0000000140237600(pUnit);
        pUnit->height = sub_00000001402376B0(pUnit);
    }
    return pUnit->width;
}

inline int PATH_GetSavedSteps(D2DynamicPathStrc* pPath, Coord_140246710** ppPoints)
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

// MISSMODE_HandleMissileCollision (Iblis-Codex 0x005AE1F0, Source/D2Game/MISSILES/MissMode.cpp).
// 0x0000000140399200
int sub_0000000140399200(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return sub_00000001403AC520(pGame, pMissile, nullptr, 1);

    if (UNITS_GetDynamicPath(pMissile)->bCollisionValid)
    {
        if (pMissilesTxtRecord->nMissileFlags26 & 2)
        {
            D2UnitStrc* pTarget = sub_0000000140398FC0(pGame, pMissile);
            if (pTarget)
                return sub_00000001403AC520(pGame, pMissile, pTarget, 0);
        }

        if (sub_000000014032D160(pGame, pMissile) == 2)
            return sub_00000001403AC520(pGame, pMissile, nullptr, 1);
    }

    const int nFrame = MISSILE_GetCurrentFrame(pMissile) - 1;
    MISSILE_SetCurrentFrame(pMissile, nFrame);
    if (nFrame <= 0)
        return sub_00000001403AC520(pGame, pMissile, nullptr, 1);

    const int nMode = pMissile->mode;
    if (!nMode)
        return 1;

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMissile);
    D2_ASSERT(pMissile->dwUnitType != 5);
    if (!pRoom || !pMissile->pDynamicPath)
        return 2;
    D2DynamicPathStrc* pPath = pMissile->pDynamicPath;

    const unsigned short nCollision = PATH_GetCollidedWithMask(pPath);
    if (nCollision & 5)
        return 2;

    if (nMode == 6 || MISSILE_GetCurrentFrame(pMissile) > MISSILE_GetActivateFrame(pMissile) || !nCollision)
        return 1;

    if (!g_00000001418AA270[nMode].pfUnitFindCallback)
        return 2;

    D2MissileUnitFindArgStrc tFindArg;
    tFindArg.pGame = pGame;
    tFindArg.pMissile = pMissile;
    tFindArg.pOwner = SUNIT_GetOwner(pGame, pMissile);
    tFindArg.pMissilesTxtRecord = pMissilesTxtRecord;
    const int nSize = UNITS_GetUnitSizeX(pMissile);
    Coord_140246710* pPoints;
    const int nCount = PATH_GetSavedSteps(pPath, &pPoints);
    for (int i = 0; i < nCount; ++i)
    {
        const int nX = pPoints[i].nX;
        const int nY = pPoints[i].nY;
        const unsigned short nHit = sub_0000000140264600(pRoom, nX, nY, nSize, g_00000001418AA270[nMode].nCollisionMask);
        if (nHit)
        {
            D2UnitStrc* pTarget = sub_0000000140281B40(pGame->nVersion, pRoom, nX, nY, g_00000001418AA270[nMode].pfUnitFindCallback, &tFindArg, nSize, 0x1C0);
            if (pTarget)
                return sub_00000001403AC520(pGame, pMissile, pTarget, 0);

            if (nHit & 4)
            {
                sub_00000001403AC520(pGame, pMissile, nullptr, 1);
                return 2;
            }
        }
    }
    return 1;
}
