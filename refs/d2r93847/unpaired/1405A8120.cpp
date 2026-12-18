// 0x00000001405A8120  Source/D2Game/Quests/QuestsFX.cpp
// Adapted from Iblis-Codex QUESTSFX_SpawnCompellingOrbMissile (1.14d, Source/D2Game/Quests/QuestsFX.cpp) and D2MOO
// (MIT): sends the orb mist from the unit to the Compelling Orb's stairs; if the missile cannot be made, the
// stairs open at once.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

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

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    int dwFrameCnt[8];                               // +0x98
};

struct D2MissileStrc
{
    unsigned int dwFlags;                            // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    D2UnitStrc* pOrigin;                             // +0x10
    D2UnitStrc* pTarget;                             // +0x18
    int nMissile;                                    // +0x20
    int nX;                                          // +0x24
    int nY;                                          // +0x28
    int nTargetX;                                    // +0x2C
    int nTargetY;                                    // +0x30
    int nGfxArg;                                     // +0x34
    int nVelocity;                                   // +0x38
    int nSkill;                                      // +0x3C
    int nSkillLevel;                                 // +0x40
    unsigned char pad0044[0x24];
    int nCastId;                                     // +0x68
    unsigned char pad006c[0x2c];
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* hRoom, int nUnitType, int nClassId);   // 0x00000001403B24B0
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc* pRoom, int bReset);   // 0x00000001402F0530
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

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

// 0x00000001405A8120
void QUESTSFX_SpawnCompellingOrbMissile(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* hStairs = UNITFINDS_FindUnitInNeighboredRooms(UNITS_GetRoom(pUnit), 2, 386);
#line 143 "D2Game\\src\\Quests\\QuestsFX.cpp"
    D2_ASSERT(hStairs);
    D2MissileStrc missileParams;
    memset(&missileParams, 0, sizeof(missileParams));
    missileParams.dwFlags = 0x420;
    missileParams.nMissile = 368;
    missileParams.pOwner = pUnit;
    missileParams.pOrigin = pUnit;
    missileParams.nTargetX = UNITS_GetClientX(hStairs);
    missileParams.nTargetY = UNITS_GetClientY(hStairs);
    missileParams.nSkillLevel = 1;
    missileParams.nCastId = -1;
    D2UnitStrc* pMissile = sub_00000001405371A0(pGame, &missileParams);
    if (pMissile)
    {
        sub_00000001403BD8A0(pMissile, UNITS_GetUnitId(hStairs, "D2Game\\src\\Quests\\QuestsFX.cpp", 160));
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(hStairs);
        DUNGEON_ToggleHasPortalFlag(pRoom, 0);
    }
    else if (UNITS_GetUnitMode(hStairs) == 0)
    {
        UNITS_ChangeAnimMode(hStairs, 1);
        const unsigned int nFrame = pGame->dwGameFrame + (static_cast<unsigned int>(DATATBLS_GetObjectsTxtRecord(pGame->nDataSet, 386)->dwFrameCnt[1]) >> 8);
        EVENT_SetEvent(pGame, hStairs, 1, nFrame, 0, 0, 0);
    }
}
