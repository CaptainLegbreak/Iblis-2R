#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct Coord_140246710 { unsigned short X, Y; };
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
struct D2MissileDataStrc
{
    char pad00[6];
    short nTargetRange;                     // 0x06
    char pad08[0x18];
    int nSourceType;                          // 0x20
    int nSourceId;                            // 0x24
    int nTargetType;                        // 0x28
    int nTargetId;                          // 0x2C
};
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
    char pad188[0x35];
    unsigned char nVersion;                 // 0x1BD
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct Record_1400C5F30 { char pad00[0x24]; unsigned char nMissileFlags24; };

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
D2UnitStrc* sub_0000000140281B40(unsigned char nVersion, D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitFindCallback pfCallback, void* pArg, int nSize, int nFlags);   // 0x0000000140281B40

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

struct Unit;
struct D2CoordStrc;
void sub_0000000140246AF0(Unit* unit, Unit* other);   // 0x0000000140246AF0
D2UnitStrc* sub_00000001403AA3B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nRange, D2UnitStrc* pTarget, D2CoordStrc* pCoord);   // 0x00000001403AA3B0

inline int MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    return pUnit->dwClassId;
}

inline D2MissileDataStrc* MISSILE_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    return pUnit->pMissileData;
}

inline void MISSILE_SetTarget(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return;
    pData->nTargetType = pTarget->dwUnitType;
    pData->nTargetId = pTarget->dwUnitId;
}

inline void MISSILE_SetSource(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    Record_1400C5F30* pRecord = sub_00000001400C5F30(pUnit->nVersion, pUnit->dwClassId);
    if (!pRecord || !(pRecord->nMissileFlags24 & 1))
        return;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return;
    pData->nSourceType = pTarget->dwUnitType;
    pData->nSourceId = pTarget->dwUnitId;
}

inline int MISSILE_GetRange(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nTargetRange;
}

struct D2MissileRetargetCapture
{
    D2GameStrc* pGame;                      // 0x00
    int nMode;                              // 0x08
    D2UnitStrc* pOwner;                     // 0x10
};

// Points a missile at a unit it touches, or at the nearest one in reach.
// 0x00000001403AC1B0
int sub_00000001403AC1B0(D2MissileRetargetCapture* pCapture, D2UnitStrc* pMissile)
{
    D2MissileUnitFindArgStrc tFindArg;
    tFindArg.pGame = pCapture->pGame;
    tFindArg.pMissile = pMissile;
    tFindArg.pOwner = pCapture->pOwner;
    tFindArg.pMissilesTxtRecord = sub_00000001400C5F30(pCapture->pGame->nVersion, MISSILE_GetClassId(pMissile));
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMissile);
    const int nX = CLIENTS_GetUnitX(pMissile);
    const int nY = CLIENTS_GetUnitY(pMissile);
    const int nSize = UNITS_GetUnitSizeX(pMissile);
    if (g_00000001418AA270[pCapture->nMode].pfUnitFindCallback)
    {
        if (D2UnitStrc* pTarget = sub_0000000140281B40(pCapture->pGame->nVersion, pRoom, nX, nY, g_00000001418AA270[pCapture->nMode].pfUnitFindCallback, &tFindArg, nSize, 0x180))
        {
            MISSILE_SetTarget(pMissile, pTarget);
            sub_0000000140246AF0(reinterpret_cast<Unit*>(pMissile), reinterpret_cast<Unit*>(pTarget));
            MISSILE_SetSource(pMissile, pTarget);
            return 1;
        }
    }
    if (D2UnitStrc* pTarget = sub_00000001403AA3B0(pCapture->pGame, pMissile, MISSILE_GetRange(pMissile), pMissile, nullptr))
    {
        MISSILE_SetTarget(pMissile, pTarget);
        sub_0000000140246AF0(reinterpret_cast<Unit*>(pMissile), reinterpret_cast<Unit*>(pTarget));
        return 1;
    }
    return 0;
}
