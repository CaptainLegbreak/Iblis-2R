// iblis: std:c++17
// Source/D2Game/Skills/SkillBar.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt40_Leap (1.14d 0x005D9D50, Source/D2Game/SKILLS/SkillBar.cpp) and D2MOO (MIT):
// the start of a leap. A monster strikes its target first (SKILLS_StartMonsterLeapAttack, inlined) and leaps to the
// mirrored point behind it (or to its target position), a player leaps to a checked free point near the target
// position (SKILLS_CanLeapToPosition inlined, 0x1405668A0); the footprint is set at the landing point and the leap is
// stored in the used skill. D2R logs a warning when the used skill was lost.
#include "D2Assert.h"

struct D2Level {char gap[0x1F8];int id;};
struct D2RoomEx {char gap[0x90];D2Level* level;};
struct D2ActiveRoomStrc {char gap[0x18];D2RoomEx* ex;};
struct D2UnitStrc;
struct D2DynamicPathStrc {char gap[2];unsigned short x;char gap4[2];unsigned short y;char gap8[8];unsigned short targetX,targetY;char gap14[0x5C];D2UnitStrc* target;};
struct D2SkillStrc;struct D2SkillList {char gap[0x18];D2SkillStrc* used;};
struct D2StatList {char gap[0x1C];int flags;char gap20[0xB10];unsigned stateFlags[8];};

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
    unsigned classId,id;int mode;unsigned char pad0010[0x28];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
    char gap40[0x48];D2StatList* stats;char gap90[0x70];D2SkillList* skills;char gap108[0x1C];unsigned flags,flagsEx;int owner;char gap130[0x48];unsigned cachedType,cachedClass;int cachedX,cachedY;char gap188[0x35];unsigned char dataset;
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



const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140067390
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140368A20
void MONSTERMODE_UpdateModeAttackStats(D2UnitStrc* pUnit, int nMode);   // 0x00000001403D5DA0
void sub_00000001403D66E0(D2UnitStrc* pUnit, D2GameStrc* pGame);   // 0x00000001403D66E0
void sub_000000014034FC30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014034FC30
void LOGMANAGER_WriteLogLine(const char* szFormat, ...);   // 0x000000014075F420
// iblis: differs a printf-style format with the file and line follows ("WARNING: Lost handle to hSkill in ... (%s:%d)")
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
// iblis: differs the owner GUID is passed as a 4-byte value object (mov r8d,0xFFFFFFFF at each call, not CSE'd)
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
int sub_00000001404277A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int* pX, int* pY);   // 0x00000001404277A0
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x0000000140264740
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSetUninterruptable);   // 0x000000014032EBF0
int SKILLS_SetVelocityForLeap(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140427B70


// Source role/ABI mappings from complete supported SkillBar caller; no callee bodies invented.
void RefreshTarget(D2GameStrc*,D2UnitStrc*); // 0x000000014032D070
D2ActiveRoomStrc* FindFree(D2ActiveRoomStrc*,D2CoordStrc*,int,int,int,int,int,int,int); // 0x0000000140265040
int CollisionPattern(D2UnitStrc*); // 0x0000000140226030
int GetSizeX(D2UnitStrc*); // 0x0000000140237600
int GetSizeY(D2UnitStrc*); // 0x00000001402376B0
struct D2Tables {char gap[0x2D0];int stateCount;};
struct D2TableSlot {D2Tables* tables;void* other;};
extern D2TableSlot dataSets[]; // 0x0000000141D259C0
struct D2StateRecord {char gap[0x12];unsigned char flags;};
D2StateRecord* GetStateRecord(unsigned char,int); // 0x0000000140180910
void RefreshUnit(D2UnitStrc*); // 0x0000000140262540
__forceinline unsigned char UNITS_GetDataSet(const D2UnitStrc*u){D2_ASSERT(u);if(u)return u->dataset;return 0;}
__forceinline D2Tables* GetTables(unsigned char n){D2_ASSERT(n>=1&&n<=3);return dataSets[n].tables;}
__forceinline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);return u->skills?u->skills->used:nullptr;}
__forceinline int UNITS_GetUnitType(D2UnitStrc*u){D2_ASSERT(u);if(u)return (int)u->dwUnitType;return 6;}
__forceinline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){return u?(int)u->id:-1;}
__forceinline D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);return u->pDynamicPath;}
__forceinline D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*g,D2UnitStrc*u){RefreshTarget(g,u);auto p=sub_000000014034AE80(u);auto t=p?p->target:nullptr;D2UnitStrc* result=nullptr;if(t!=u)result=t;return result;}
__forceinline int PATH_GetXPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->x;}
__forceinline int PATH_GetYPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->y;}
__forceinline int sub_000000014034C2C0(D2UnitStrc*u){if(u->flags&0x10000)return 1;if(u->dwUnitType==0)return u->mode==0||u->mode==17;if(u->dwUnitType==1)return u->mode==0||u->mode==12;return(u->flagsEx&0x4000000)!=0;}
__forceinline int sub_000000014034B580(D2UnitStrc*u){if(u->cachedType!=u->dwUnitType||u->cachedClass!=u->classId){u->cachedClass=u->classId;u->cachedType=u->dwUnitType;u->cachedX=GetSizeX(u);u->cachedY=GetSizeY(u);}return u->cachedX;}
__forceinline D2ActiveRoomStrc* COLLISION_FindFreeSpotWithStep(D2ActiveRoomStrc*r,D2CoordStrc*c,int size,int mask,int step){return FindFree(r,c,0,size,mask,mask,step,50,1);}
__forceinline void sub_000000014034F430(D2UnitStrc*u,D2SkillStrc*s,D2UnitGUIDStrc guid){if(u->skills)u->skills->used=s;u->owner=guid.nValue;}
__forceinline int sub_00000001402F0750(D2ActiveRoomStrc*r){if(!r)return 0;switch(r->ex->level->id){case 1:case 40:case 75:case 103:case 109:return 1;default:return 0;}}
__forceinline int PATH_GetUnitCollisionPattern(D2UnitStrc*u){return CollisionPattern(u);}
__forceinline void PATH_SetTargetPoint(D2DynamicPathStrc*p,int x,int y){if(p){p->targetX=(unsigned short)x;p->targetY=(unsigned short)y;p->target=nullptr;}}
__forceinline void SKILLS_SetFlags(D2SkillStrc*s,int value){D2_ASSERT(s);*(unsigned*)((char*)s+0x14)=value;}
// Full actual STATLIST_ToggleState return scope (Codex StatsEx.cpp1177), separate from refresh wrapper.
__forceinline void STATLIST_ToggleState(D2UnitStrc*u,int state,int set){
 if(u){auto st=u->stats;if(st&&(st->flags&0x80000000)){unsigned bit=1u<<(state&31);unsigned was=st->stateFlags[state>>5]&bit;
  if(set)st->stateFlags[state>>5]|=bit;else st->stateFlags[state>>5]&=~bit;
  if(!was){if(!set)return;}else{if(set)return;}
  st->stateFlags[(state>>5)+(GetTables(UNITS_GetDataSet(u))->stateCount+31)/32]|=bit;
  auto rec=GetStateRecord(UNITS_GetDataSet(u),state);if(rec){if(set){if(rec->flags&2)u->flagsEx|=8;}}
 }}
}
__forceinline void STATES_ToggleState(D2UnitStrc*u,int state,int set){
 if(state>=0&&state<GetTables(UNITS_GetDataSet(u))->stateCount){STATLIST_ToggleState(u,state,set);RefreshUnit(u);}
}

__forceinline int CLIENTS_GetUnitX(const D2UnitStrc* pUnit)
{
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

__forceinline int CLIENTS_GetUnitY(const D2UnitStrc* pUnit)
{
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

static __forceinline void SKILLS_StartMonsterLeapAttack(D2GameStrc* pGame, D2UnitStrc* pTarget, D2SkillStrc* pSkill, D2UnitStrc* pUnit)
{
    MONSTERMODE_UpdateModeAttackStats(pUnit, 4);
    sub_00000001403D66E0(pUnit, pGame);
    sub_000000014034FC30(pGame, pUnit, pTarget, 0, true);
    if (!UNITS_GetUsedSkill(pUnit))
    {
        LOGMANAGER_WriteLogLine("WARNING: Lost handle to hSkill in sMonsterAttackInLeap (%s:%d)", "", 0); // labelled retail logging site: stripped file/line metadata, observed three-argument log ABI
        return;
    }

    pSkill->nTargetType = UNITS_GetUnitType(pTarget);
    pSkill->nTargetGUID = UNITS_GetUnitId(pTarget, "", 0); // labelled retail logging site: stripped file/line metadata, observed three-argument log ABI
}

static __forceinline int SKILLS_CanLeapToPosition(D2UnitStrc* pUnit, int nX, int nY, int nSkillId)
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

    if (!(pSkillsTxtRecord->nFlags25 & static_cast<unsigned char>(1u)) && sub_00000001402F0750(pRoom))
    {
        return 0;
    }

    return 1;
}

// 0x0000000140427C00
int SKILLS_SrvSt40_Leap(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0; // Actual Codex returns for absent used skill; current target has no skill-null assertion.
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

            nX = CLIENTS_GetUnitX(pTarget);
            nY = CLIENTS_GetUnitY(pTarget);
            nX = 2 * nX - CLIENTS_GetUnitX(pUnit);
            nY = 2 * nY - CLIENTS_GetUnitY(pUnit);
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

        if (!sub_00000001404277A0(pGame, pUnit, nSkillId, nSkillLevel, &nX, &nY))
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
        LOGMANAGER_WriteLogLine("WARNING: Lost handle to hSkill in sBarStartLeap (%s:%d)", "", 0); // labelled retail logging site: stripped file/line metadata, observed three-argument log ABI
        return 1;
    }

    pSkill->nParam1 = nX;
    pSkill->nParam2 = nY;
    if (bIsMonster)
    {
        pSkill->nTargetX = CLIENTS_GetUnitX(pUnit);
        pSkill->nTargetY = CLIENTS_GetUnitY(pUnit);
        D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
        if (pTarget)
        {
            pSkill->nTargetType = UNITS_GetUnitType(pTarget);
            pSkill->nTargetGUID = UNITS_GetUnitId(pTarget, "", 0); // labelled retail logging site: stripped file/line metadata, observed three-argument log ABI
            PATH_SetTargetPoint(sub_000000014034AE80(pUnit), nX, nY);
        }

        SKILLS_SetFlags(pSkill, 0x80);
        return 1;
    }

    SKILLS_SetVelocityForLeap(pGame, pUnit, pSkill);
    return 1;
}
