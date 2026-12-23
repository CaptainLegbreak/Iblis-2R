#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2DynamicPathStrc
{
    char _unk0x00[0x10];
    unsigned short nTargetPosX;                // 0x10
    unsigned short nAimY;                // 0x12
    char _unk0x14[0x34 - 0x14];
    int nUnk34;                        // 0x34
    char _unk0x38[0x50 - 0x38];
    int nSkillId;                          // 0x50
    char _unk0x54[0x70 - 0x54];
    D2UnitStrc* pTargetUnit;                // 0x70
    int nTargetType;                        // 0x78
    int nTargetId;                          // 0x7C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x08 - 0x04];
    int dwUnitId;                           // 0x08
    char _unk0x0C[0x38 - 0x0C];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char _unk0x40[0xD8 - 0x40];
    D2GameStrc* pUnkD8;                      // 0xD8
};

struct D2AiTargetArgsStrc
{
    D2UnitStrc* pTarget;                    // 0x00
    char _unk0x08[0x18 - 0x08];
    int nDistance;                          // 0x18
    char _unk0x1C[0x28 - 0x1C];
    D2UnitStrc* pIgnoredTarget;             // 0x28
    char _unk0x30[0x70 - 0x30];
};

void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
void sub_000000014026CD40(D2DynamicPathStrc* pPath, int nPathType);   // 0x000000014026CD40
// iblis: differs the same object, seen through the types this unit names
int sub_000000014026B2A0(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_0000000140414A50(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTargetArgsStrc* pArgs, void* pfCallback, int nCallbackId);   // 0x0000000140414A50
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != UNIT_TILE);
    return pUnit->pDynamicPath;
}

inline void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pTarget)
{
    pPath->pTargetUnit = pTarget;
    if (pTarget)
    {
        pPath->nTargetType = pTarget->dwUnitType;
        pPath->nTargetId = pTarget->dwUnitId;
    }
}

inline void PATH_SetTargetPos(D2DynamicPathStrc* pPath, unsigned short nX, unsigned short nY)
{
    pPath->nTargetPosX = nX;
    pPath->nAimY = nY;
    pPath->pTargetUnit = nullptr;
}

// Whether a monster that can't reach its target should take another one: tries the path, then looks for a target near.
// After Iblis-Codex's AIUTIL_ShouldUseAlternativeTarget.
// 0x0000000140413680
int AIUTIL_ShouldUseAlternativeTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc** ppTarget, int* pTargetDistance, D2UnitStrc* pAlternativeTarget, int nAlternativeDistance)
{
    if (pUnit && pUnit->dwUnitType == UNIT_PLAYER)
    {
        return 0;
    }
    if (!pAlternativeTarget)
    {
        return 0;
    }
    D2UnitStrc* pCurrentTarget = *ppTarget;
    if (!pCurrentTarget)
    {
        return 1;
    }
    if (nAlternativeDistance > 5)
    {
        return 0;
    }

    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pUnit);
    if (!pPath)
    {
        return 0;
    }
    const int nPathType = pPath->nSkillId;
    sub_0000000140378760(pGame, pUnit);
    D2UnitStrc* pPathTarget = pPath->pTargetUnit;
    const unsigned short nX = pPath->nTargetPosX;
    const unsigned short nY = pPath->nAimY;
    PATH_SetTargetUnit(pPath, pCurrentTarget);
    sub_000000014026CD40(pPath, 2);
    sub_000000014026B2A0(pPath, pUnit, 0, 1);
    PATH_SetTargetUnit(pPath, pPathTarget);
    PATH_SetTargetPos(pPath, nX, nY);
    sub_000000014026CD40(pPath, nPathType);
    if (pPath->nUnk34)
    {
        return 0;
    }

    D2AiTargetArgsStrc tArgs;
    tArgs.pTarget = nullptr;
    tArgs.nDistance = 0x7FFFFFFF;
    tArgs.pIgnoredTarget = pCurrentTarget;
    sub_0000000140414A50(pUnit->pUnkD8, pUnit, &tArgs, nullptr, 6);
    if (!tArgs.pTarget || tArgs.nDistance >= 20)
    {
        return 1;
    }
    *ppTarget = tArgs.pTarget;
    *pTargetDistance = tArgs.nDistance;
    return 0;
}
