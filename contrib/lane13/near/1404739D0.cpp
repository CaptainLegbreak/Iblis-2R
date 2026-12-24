#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
};
struct D2PathPointStrc
{
    unsigned int dwPrecisionX;              // 0x00
    unsigned int dwPrecisionY;              // 0x04
};
struct D2DynamicPathStrc
{
    D2PathPointStrc nCurrent;               // 0x00
    char unk0x08[0x8];
    unsigned short wTargetX;                // 0x10
    unsigned short wTargetY;                // 0x12
    char unk0x14[0x34];
    unsigned int dwFlags;                   // 0x48
    char unk0x4C[0x4];
    int nPathType;                          // 0x50
    int nPreviousPathType;                  // 0x54
    char unk0x58[0x18];
    D2UnitStrc* pTargetUnit;                // 0x70
    char unk0x78[0x28];
    int nVelocity;                          // 0xA0
    int nPreviousVelocity;                  // 0xA4
    char unk0xA8[0x14];
    unsigned char nDistMax;                 // 0xBC
    unsigned char nDist;                    // 0xBD
    char unk0xBE;
    unsigned char nStepNum;                 // 0xBF
    char unk0xC0[0x4];
    int nDirectionOffset;                   // 0xC4
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x40[0xC];
    int dwAnimSpeed;                        // 0x04C
    int dwAnimSpeedCopy;                    // 0x050
    char unk0x54[0x10];
    int dwFrame;                            // 0x064
};
struct D2JumpArgsStrc
{
    char unk0x00[0x14];
    int bStarted;                           // 0x14
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void sub_000000014028BBE0(D2DynamicPathStrc* pPath, D2PathPointStrc tPoint, D2ActiveRoomStrc* pHintRoom);   // 0x000000014028BBE0
void sub_000000014026B2A0(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, void* pArg3, int nArg4);   // 0x000000014026B2A0

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline bool DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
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

inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    return DUNGEON_IsTownLevelId(pRoom->pDrlgRoom->pLevel->nLevelId);
}

inline void PATH_SetTypeKnockback(D2DynamicPathStrc* pPath)
{
    if (!(pPath->dwFlags & 0x4000))
        pPath->nPreviousPathType = pPath->nPathType;
    if (!(pPath->dwFlags & 0x10000))
        pPath->nPreviousVelocity = pPath->nVelocity;
    pPath->nPathType = 8;
    pPath->dwFlags = 0x1E600 | (pPath->dwFlags & 0xFFF800FF);
    pPath->nDirectionOffset = 0;
    D2_ASSERT(pPath->nPreviousPathType != 11);
    D2_ASSERT(pPath->nPreviousPathType != 8);
}

inline void PATH_CenterPosition(D2DynamicPathStrc* pPath)
{
    D2PathPointStrc tPoint;
    tPoint.dwPrecisionX = (pPath->nCurrent.dwPrecisionX & 0xFFFF0000) + 0x8000;
    tPoint.dwPrecisionY = (pPath->nCurrent.dwPrecisionY & 0xFFFF0000) + 0x8000;
    sub_000000014028BBE0(pPath, tPoint, nullptr);
}

// Pushes a unit on to the point as far again past the given one, unless that is in town. 0 when it can't.
// 0x00000001404739D0
int sub_00000001404739D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2JumpArgsStrc* pArgs, int nX, int nY)
{
    if (!pArgs)
        return 0;
    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pUnit);
    if (!pPath)
        return 0;
    if (!pArgs->nX || !pArgs->nY)
        return 0;
    pArgs->bStarted = 1;
    const int nTargetX = 2 * nX - pArgs->nX;
    const int nTargetY = 2 * nY - pArgs->nY;
    pUnit->dwAnimSpeed = (pUnit->dwAnimSpeed & 0xFF) + 0xC00;
    pUnit->dwAnimSpeedCopy = pUnit->dwAnimSpeed;
    pUnit->dwFrame = ((pUnit->dwFrame >> 8) + 1) * 256;
    PATH_CenterPosition(pPath);
    pPath->nDistMax = 5;
    pPath->nDist = 5;
    pPath->nStepNum = 0;
    pPath->pTargetUnit = nullptr;
    if (DUNGEON_IsRoomInTown(sub_000000014029DA80(UNITS_GetRoom(pUnit), nTargetX, nTargetY)))
        return 0;
    pPath->wTargetX = nTargetX;
    pPath->wTargetY = nTargetY;
    pPath->pTargetUnit = nullptr;
    PATH_SetTypeKnockback(pPath);
    pPath->nDistMax = 5;
    sub_000000014026B2A0(pPath, pUnit, nullptr, 1);
    return 1;
}
