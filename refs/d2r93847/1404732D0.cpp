// iblis: std:c++17
// 0x0000000140569C60  Source/D2Game/Skills/SkillBar.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt40_Leap (1.14d 0x005D9D50, Source/D2Game/SKILLS/SkillBar.cpp) and D2MOO (MIT):
// the start of a leap. A monster strikes its target first (SKILLS_StartMonsterLeapAttack, inlined) and leaps to the
// mirrored point behind it (or to its target position), a player leaps to a checked free point near the target
// position (SKILLS_CanLeapToPosition inlined, 0x1405668A0); the footprint is set at the landing point and the leap is
// stored in the used skill. D2R logs a warning when the used skill was lost.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2SkillsTxt
{
    char _unk0x00[0x25];
    unsigned char nFlags25;                          // +0x25
};

struct D2SkillStrc
{
    char _unk0x00[0x18];
    int nTargetX;                                    // +0x18
    int nTargetY;                                    // +0x1C
    char _unk0x20[0x4];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
    int nTargetType;                                 // +0x2C
    int nTargetGUID;                                 // +0x30
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2UnitGUIDStrc
{
    int nValue;
};

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
void MONSTERMODE_UpdateModeAttackStats(D2UnitStrc* pUnit, int nMode);   // 0x0000000140588D50
void sub_0000000140588800(D2UnitStrc* pUnit, D2GameStrc* pGame);   // 0x0000000140588800
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
void LOGMANAGER_WriteLogLine(const char* szFormat, ...);   // 0x0000000140A21B90
// iblis: differs a printf-style format with the file and line follows ("WARNING: Lost handle to hSkill in ... (%s:%d)")
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
int sub_000000014034B580(D2UnitStrc* pUnit);   // 0x000000014034B580
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_FindFreeSpotWithStep(D2ActiveRoomStrc* pRoom, D2CoordStrc* pSpawnPoint, int nUnitSize, int nMask, int bOnlyCheckSpecialArea);   // 0x0000000140362F90
void sub_000000014034F430(D2UnitStrc* pUnit, D2SkillStrc* pSkill, D2UnitGUIDStrc tOwnerGUID);   // 0x000000014034F430
// iblis: differs the owner GUID is passed as a 4-byte value object (mov r8d,0xFFFFFFFF at each call, not CSE'd)
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int sub_00000001405668A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int* pX, int* pY);   // 0x00000001405668A0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140341870
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x0000000140363CF0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSetUninterruptable);   // 0x000000014048E820
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void PATH_SetTargetPoint(D2DynamicPathStrc* pPath, int nTargetX, int nTargetY);   // 0x0000000140342A50
void SKILLS_SetFlags(D2SkillStrc* ptSkill, int nValue);   // 0x000000014033EC20
int SKILLS_SetVelocityForLeap(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014056BB10
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

static void SKILLS_StartMonsterLeapAttack(D2GameStrc* pGame, D2UnitStrc* pTarget, D2SkillStrc* pSkill, D2UnitStrc* pUnit)
{
    MONSTERMODE_UpdateModeAttackStats(pUnit, 4);
    sub_0000000140588800(pUnit, pGame);
    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    if (!UNITS_GetUsedSkill(pUnit))
    {
#line 1792 "D2Game\\src\\Skills\\SkillBar.cpp"
        LOGMANAGER_WriteLogLine("WARNING: Lost handle to hSkill in sMonsterAttackInLeap (%s:%d)", __FILE__, __LINE__);
        return;
    }

    pSkill->nTargetType = UNITS_GetUnitType(pTarget);
#line 1797 "D2Game\\src\\Skills\\SkillBar.cpp"
    pSkill->nTargetGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
}

static int SKILLS_CanLeapToPosition(D2UnitStrc* pUnit, int nX, int nY, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(UNITS_GetDataSet(pUnit), nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return 0;
    }

    pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (!pRoom)
    {
        return 0;
    }

    if (!(pSkillsTxtRecord->nFlags25 & static_cast<unsigned char>(gdwBitMasks[0])) && sub_00000001402F0750(pRoom))
    {
        return 0;
    }

    return 1;
}

// 0x0000000140569C60
int SKILLS_SrvSt40_Leap(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
#line 1869 "D2Game\\src\\Skills\\SkillBar.cpp"
        D2_ASSERT(pSkill);
        return 0;
    }

    const int bIsMonster = UNITS_GetUnitType(pUnit) == 1;

    int nX;
    int nY;

    if (bIsMonster)
    {
        D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
        if (!pTarget)
        {
            if (D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
            {
                pSkill->nTargetGUID = -1;
            }
            else
            {
                goto LeapFailed;
            }
        }
        else
        {
            SKILLS_StartMonsterLeapAttack(pGame, pTarget, pSkill, pUnit);
            if (sub_000000014034C2C0(pUnit))
            {
                return 0;
            }

            nX = UNITS_GetClientX(pTarget);
            nY = UNITS_GetClientY(pTarget);
            nX = 2 * nX - UNITS_GetClientX(pUnit);
            nY = 2 * nY - UNITS_GetClientY(pUnit);
        }

        D2CoordStrc coords;
        coords.nX = nX;
        coords.nY = nY;
        if (!COLLISION_FindFreeSpotWithStep(UNITS_GetRoom(pUnit), &coords, sub_000000014034B580(pUnit), 0x3C01, 0))
        {
LeapFailed:
            sub_000000014034F430(pUnit, nullptr, D2UnitGUIDStrc{ -1 });
            return 0;
        }

        nX = coords.nX;
        nY = coords.nY;
    }
    else
    {
        if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
        {
            return 0;
        }

        if (!SKILLS_CanLeapToPosition(pUnit, nX, nY, nSkillId))
        {
            return 0;
        }

        if (!sub_00000001405668A0(pGame, pUnit, nSkillId, nSkillLevel, &nX, &nY))
        {
            return 0;
        }
    }

    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nX, nY);
    COLLISION_SetMaskWithPattern(pRoom, nX, nY, PATH_GetUnitCollisionPattern(pUnit), 0x80);
    SUNIT_SetUninterruptable(pUnit, 1);
    STATES_ToggleState(pUnit, 0x12, 1);
    if (!UNITS_GetUsedSkill(pUnit))
    {
#line 1940 "D2Game\\src\\Skills\\SkillBar.cpp"
        LOGMANAGER_WriteLogLine("WARNING: Lost handle to hSkill in sBarStartLeap (%s:%d)", __FILE__, __LINE__);
        return 1;
    }

    pSkill->nParam1 = nX;
    pSkill->nParam2 = nY;
    if (bIsMonster)
    {
        pSkill->nTargetX = UNITS_GetClientX(pUnit);
        pSkill->nTargetY = UNITS_GetClientY(pUnit);
        D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
        if (pTarget)
        {
            pSkill->nTargetType = UNITS_GetUnitType(pTarget);
#line 1956 "D2Game\\src\\Skills\\SkillBar.cpp"
            pSkill->nTargetGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
            PATH_SetTargetPoint(sub_000000014034AE80(pUnit), nX, nY);
        }

        SKILLS_SetFlags(pSkill, 0x80);
        return 1;
    }

    SKILLS_SetVelocityForLeap(pGame, pUnit, pSkill);
    return 1;
}
