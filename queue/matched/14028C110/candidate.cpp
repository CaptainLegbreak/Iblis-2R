// PATH_TestStepCollision (Iblis-Codex 0x0064FF90, Source/D2Common/Unknown_0064FAD0.cpp): moves the unit's footprint in the
// collision map one step of its path on, and says whether nothing stands in the way.
#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};

struct D2DynamicPathStrc
{
    char _unk0x00[0x20];
    D2ActiveRoomStrc* pRoom;                // 0x20
    char _unk0x28[0x40 - 0x28];
    D2UnitStrc* pUnit;                      // 0x40
    unsigned int dwFlags;                   // 0x48
    char _unk0x4C[0x58 - 0x4C];
    int nMissilePattern;                         // 0x58
    int nMode;                 // 0x5C
    int nFootprintMask;            // 0x60
    int nVelocity;             // 0x64
    unsigned short nCollided;       // 0x68
};

void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402AC750
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402AC4B0
void sub_00000001402AC680(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402AC680
unsigned short sub_00000001402AC370(D2ActiveRoomStrc* pRoom, int nX, int nY, int nKind, int nMask);   // 0x00000001402AC370
void sub_00000001402AC3F0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, unsigned int nMask);   // 0x00000001402AC3F0
unsigned short sub_00000001402ABE20(D2ActiveRoomStrc* pRoom, int nX, int nY, int nSize, int nMask);   // 0x00000001402ABE20

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int GAME_GetUnitTypeOrInvalid(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }

inline void COLLISION_SetUnitCollisionMask(D2ActiveRoomStrc* pRoom, int nX1, int nY1, int nX2, int nY2, int nPattern, int nMask)
{
    if (!pRoom)
        return;
    COLLISION_ResetMaskWithPattern(pRoom, nX1, nY1, nPattern, nMask);
    COLLISION_SetMaskWithPattern(pRoom, nX2, nY2, nPattern, nMask);
}

inline unsigned short COLLISION_TryMoveUnitCollisionMask(D2ActiveRoomStrc* pRoom, int nX1, int nY1, int nX2, int nY2, int nSize, int nFootprint, int nMoveMask)
{
    sub_00000001402AC680(pRoom, nX1, nY1, nSize, nFootprint);
    const unsigned short nMask = sub_00000001402AC370(pRoom, nX2, nY2, nSize, nMoveMask);
    if (nMask & 5)
        sub_00000001402AC3F0(pRoom, nX1, nY1, nSize, nFootprint);
    else
        sub_00000001402AC3F0(pRoom, nX2, nY2, nSize, nFootprint);
    return nMask;
}

inline unsigned short COLLISION_TryTeleportUnitCollisionMask(D2ActiveRoomStrc* pRoom, int nX1, int nY1, int nX2, int nY2, int nPattern, int nFootprint, int nMoveMask)
{
    COLLISION_ResetMaskWithPattern(pRoom, nX1, nY1, nPattern, nFootprint);
    const unsigned short nMask = sub_00000001402ABE20(pRoom, nX2, nY2, nPattern, nMoveMask);
    if (!nMask)
        COLLISION_SetMaskWithPattern(pRoom, nX2, nY2, nPattern, nFootprint);
    else
        COLLISION_SetMaskWithPattern(pRoom, nX1, nY1, nPattern, nFootprint);
    return nMask;
}

// 0x000000014028C110
int sub_000000014028C110(D2DynamicPathStrc* pPath, D2PathPointStrc tNext, D2PathPointStrc tCurrent)
{
    if (pPath->dwFlags & 4)
    {
        D2_ASSERT(GAME_GetUnitTypeOrInvalid(pPath->pUnit) == 0 || GAME_GetUnitTypeOrInvalid(pPath->pUnit) == 1);
        COLLISION_SetUnitCollisionMask(pPath->pRoom, tCurrent.X, tCurrent.Y, tNext.X, tNext.Y, pPath->nMode, pPath->nFootprintMask);
        return 1;
    }

    const unsigned int bMissile = pPath->dwFlags & 0x40000;
    int nMoveTestCollisionMask = pPath->nVelocity;
    if (nMoveTestCollisionMask == 0x3401)
        nMoveTestCollisionMask = 0x3C01;

    if (bMissile)
        pPath->nCollided |= COLLISION_TryMoveUnitCollisionMask(pPath->pRoom, tCurrent.X, tCurrent.Y, tNext.X, tNext.Y, pPath->nMissilePattern, pPath->nFootprintMask, nMoveTestCollisionMask);
    else
        pPath->nCollided |= COLLISION_TryTeleportUnitCollisionMask(pPath->pRoom, tCurrent.X, tCurrent.Y, tNext.X, tNext.Y, pPath->nMode, pPath->nFootprintMask, nMoveTestCollisionMask);

    const unsigned short nCollidedWithMask = pPath->nCollided;
    if (nCollidedWithMask && !bMissile)
        return 0;
    if (bMissile && (nCollidedWithMask & 5))
        return 0;
    return 1;
}
