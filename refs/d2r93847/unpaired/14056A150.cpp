// 0x000000014056A150  Source/D2Game/Skills/SkillBar.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt41_LeapAttack (1.14d, Source/D2Game/SKILLS/SkillBar.cpp) and D2MOO (MIT): D2R
// also walks the line from the unit to the landing spot before it leaps; a monster's path is pointed at the spot,
// a player's leap gets its velocity.
#include "D2Assert.h"

struct D2GameStrc;
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;
struct D2SkillsTxt;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
    int nParam3;                                     // +0x2C
    int nParam4;                                     // +0x30
};

D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nFlags);   // 0x000000014033DD40
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_000000014033CC50(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int* pX, int* pY, bool bArg5);   // 0x000000014033CC50
int sub_000000014034A7D0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014034A7D0
int sub_0000000140348650(D2UnitStrc*, D2UnitStrc*, int, int);   // 0x0000000140348650
int SKILLS_StartBasicAttack(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* hTarget);   // 0x0000000140438CB0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140341870
D2ActiveRoomStrc* PATH_GetRoom(D2DynamicPathStrc* pDynamicPath);   // 0x0000000140341C30
int sub_0000000140364700(D2ActiveRoomStrc* pRoom, unsigned short nX, unsigned short nY, unsigned short* pTargetX, unsigned short* pTargetY, int nCollisionPattern, int nArg7);   // 0x0000000140364700
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x0000000140363CF0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSetUninterruptable);   // 0x000000014048E820
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void SKILLS_SetFlags(D2SkillStrc* ptSkill, int nValue);   // 0x000000014033EC20
void PATH_SetTargetPoint(D2DynamicPathStrc* pPath, int nTargetX, int nTargetY);   // 0x0000000140342A50
int SKILLS_SetVelocityForLeap(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014056BB10
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void SKILLS_StunMonster(D2GameStrc* pGame, D2UnitStrc* pUnused, D2UnitStrc* pUnit, int nDelay);   // 0x0000000140434B20
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30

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

static __forceinline void UNITS_SetTargetPoint(D2UnitStrc* pUnit, int nX, int nY)
{
    D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
    PATH_SetTargetPoint(pPath, nX, nY);
}

// 0x000000014056A150
int SKILLS_SrvSt41_LeapAttack(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0);
#line 2239 "D2Game\\src\\Skills\\SkillBar.cpp"
    D2_ASSERT(pSkill);
    if (!pSkill)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    int nX;
    int nY;
    if (!sub_000000014033CC50(pUnit, pTarget, &nX, &nY, false))
    {
        const int nReach = sub_000000014034A7D0(pUnit, pTarget);
        if (pTarget && sub_0000000140348650(pUnit, pTarget, nReach, 0))
        {
            SKILLS_StartBasicAttack(pGame, pUnit, pTarget);
            return 1;
        }

        return 0;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return 0;
    }

    D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
    unsigned short nTargetX = static_cast<unsigned short>(nX);
    unsigned short nTargetY = static_cast<unsigned short>(nY);
    const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
    const int nUnitY = UNITS_GetClientY(pUnit);
    const int nUnitX = UNITS_GetClientX(pUnit);
    D2ActiveRoomStrc* pPathRoom = PATH_GetRoom(pPath);
    if (!sub_0000000140364700(pPathRoom, nUnitX, nUnitY, &nTargetX, &nTargetY, nPattern, 0))
    {
        return 0;
    }

    COLLISION_SetMaskWithPattern(pRoom, nX, nY, PATH_GetUnitCollisionPattern(pUnit), 0x80);
    SUNIT_SetUninterruptable(pUnit, 1);
    pSkill->nParam1 = nX;
    pSkill->nParam2 = nY;
    if (pTarget)
    {
        pSkill->nParam3 = UNITS_GetUnitType(pTarget);
        pSkill->nParam4 = UNITS_GetUnitId(pTarget, "D2Game\\src\\Skills\\SkillBar.cpp", 2297);
    }
    else
    {
        pSkill->nParam3 = 6;
    }

    if (pUnit->dwUnitType == 1)
    {
        SKILLS_SetFlags(pSkill, 0x1080);
        UNITS_SetTargetPoint(pUnit, nX, nY);
    }
    else
    {
        SKILLS_SetVelocityForLeap(pGame, pUnit, pSkill);
    }

    STATES_ToggleState(pUnit, 0x12, 1);
    if (pTarget && STATES_CheckState(pTarget, 0x36))
    {
        SKILLS_StunMonster(pGame, pUnit, pTarget, 100);
    }

    return 1;
}
