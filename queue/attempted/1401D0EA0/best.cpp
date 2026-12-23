// Iblis-Codex: SKILLSBAR_EndLeapPath (Source/D2Client/SKILLS/SkillsBar.cpp).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc
{
    char aPad000[0x48];
    unsigned int dwFlags;                   // 0x48
    char aPad04C[4];
    int nStepNum;                           // 0x50
    int nType;                              // 0x54
    char aPad058[0xC];
    int nMoveTestMask;                      // 0x64
    char aPad068[0x5C];
    int nUnkC4;                             // 0xC4
};
struct Unit
{
    int nType;                              // 0x000
    char aPad004[8];
    int nMode;                              // 0x00C
    char aPad010[0x28];
    D2DynamicPathStrc* pPath;               // 0x038
    char aPad040[0xE4];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagsEx;                 // 0x128
};
void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402AC750
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
void sub_000000014026CC80(D2DynamicPathStrc* pPath, int nMask);   // 0x000000014026CC80
void sub_000000014026CD40(D2DynamicPathStrc* pPath, int nType);   // 0x000000014026CD40
void sub_000000014026C7B0(D2UnitStrc* pUnit, int bKeep);   // 0x000000014026C7B0

inline D2UnitStrc* Cast(Unit* pUnit) { return reinterpret_cast<D2UnitStrc*>(pUnit); }
inline D2DynamicPathStrc* UNITS_GetDynamicPath(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nType != 5);
    return pUnit->pPath;
}
inline void PATH_SetMoveTestCollisionMask(D2DynamicPathStrc* pPath, int nMask) { pPath->nMoveTestMask = nMask; }
// PATH_SetType (0x14026CD40) for type 7: its row in the flag table is 0x21900 and its offset 0, which link-time code
// generation read from the constant tables.
inline void PATH_SetTypeSeven(D2DynamicPathStrc* pPath)
{
    pPath->dwFlags = (pPath->dwFlags & 0xFFF800FF) | 0x21900;
    pPath->nStepNum = 7;
    pPath->nUnkC4 = 0;
    D2_ASSERT(pPath->nType != 11);
    D2_ASSERT(pPath->nType != 8);
}
__forceinline bool CUNIT_IsDeadOrDying(Unit* pUnit)
{
    if (!pUnit || (pUnit->dwFlags & 0x10000))
        return true;
    switch (pUnit->nType)
    {
    case 0:
        return pUnit->nMode == 0 || pUnit->nMode == 17;
    case 1:
        return pUnit->nMode == 0 || pUnit->nMode == 12;
    default:
        if (pUnit->dwFlagsEx & 0x4000000)
            return true;
        return false;
    }
}

// Ends a leap: frees the cell it was going to, gives the path back the way units walk, and settles the dead.
// 0x00000001401D0EA0
void sub_00000001401D0EA0(Unit* pUnit, int nX, int nY)
{
    D2DynamicPathStrc* const pPath = UNITS_GetDynamicPath(pUnit);
    const int nType = pUnit->nType;
    D2ActiveRoomStrc* const pRoom = UNITS_GetRoom(Cast(pUnit));
    if (!pPath || !pRoom)
        return;

    if (nType != 1)
    {
        if (nX && nY)
            COLLISION_ResetMaskWithPattern(pRoom, nX, nY, PATH_GetUnitCollisionPattern(Cast(pUnit)), 0x80);
        sub_000000014026CC80(pPath, 0x80);
        PATH_SetMoveTestCollisionMask(pPath, 0x1C09);
        PATH_SetTypeSeven(pPath);
    }
    else
    {
        if (nX && nY)
            COLLISION_ResetMaskWithPattern(pRoom, nX, nY, PATH_GetUnitCollisionPattern(Cast(pUnit)), 0x100);
        sub_000000014026CC80(pPath, 0x100);
        PATH_SetMoveTestCollisionMask(pPath, 0x3C01);
        sub_000000014026CD40(pPath, 2);
    }

    if (CUNIT_IsDeadOrDying(pUnit))
        sub_000000014026C7B0(Cast(pUnit), 0);
}
