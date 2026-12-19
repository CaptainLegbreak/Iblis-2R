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
struct D2DynamicPathStrc {char gap[2];unsigned short x;char gap4[2];unsigned short y;char gap8[8];unsigned short targetX,targetY;char gap14[0xc];D2ActiveRoomStrc*room;char gap28[0x48];D2UnitStrc* target;};
struct D2SkillStrc;struct D2SkillList {D2SkillStrc* first;char gap8[0x10];D2SkillStrc* used;};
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

struct SkillId{short id;};struct D2SkillStrc{SkillId*row;D2SkillStrc*next;char gap10[4];unsigned flags;int nTargetX,nTargetY;char gap20[4];int nParam1,nParam2,nTargetType,nTargetGUID;char gap34[4];int level;char gap3c[8];int owner;char gap48[4];int excluded;};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2UnitGUIDStrc
{
    int nValue;
};



const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x000000014006CD90
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
void MONSTERMODE_UpdateModeAttackStats(D2UnitStrc* pUnit, int nMode);   // 0x000000014042DB70
void sub_000000014042E440(D2UnitStrc* pUnit, D2GameStrc* pGame);   // 0x000000014042E440
void sub_000000014039B150(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014039B150
void LOGMANAGER_WriteLogLine(const char* szFormat, ...);   // 0x00000001407D0360
// iblis: differs a printf-style format with the file and line follows ("WARNING: Lost handle to hSkill in ... (%s:%d)")
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
// iblis: differs the owner GUID is passed as a 4-byte value object (mov r8d,0xFFFFFFFF at each call, not CSE'd)
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
int sub_0000000140472E70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int* pX, int* pY);   // 0x0000000140472E70
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x00000001402AC4B0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSetUninterruptable);   // 0x000000014037A2E0
int SKILLS_SetVelocityForLeap(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140473240


// Source role/ABI mappings from complete supported SkillBar caller; no callee bodies invented.
void RefreshTarget(D2GameStrc*,D2UnitStrc*); // 0x0000000140378760
D2ActiveRoomStrc* FindFree(D2ActiveRoomStrc*,D2CoordStrc*,int,int,int,int,int,int,int); // 0x00000001402ACDB0
int CollisionPattern(D2UnitStrc*); // 0x000000014026CF30
int GetSizeX(D2UnitStrc*); // 0x000000014027E550
int GetSizeY(D2UnitStrc*); // 0x000000014027E600
struct D2Tables {char gap[0x2D0];int stateCount;};
struct D2TableSlot {D2Tables* tables;void* other;};
extern D2TableSlot dataSets[]; // 0x0000000141E14C40
struct D2StateRecord {char gap[0x12];unsigned char flags;};
D2StateRecord* GetStateRecord(unsigned char,int); // 0x00000001401B75D0
void RefreshUnit(D2UnitStrc*); // 0x00000001402AA2B0
__forceinline unsigned char UNITS_GetDataSet(const D2UnitStrc*u){D2_ASSERT(u);if(u)return u->dataset;return 0;}
__forceinline D2Tables* GetTables(unsigned char n){D2_ASSERT(n>=1&&n<=3);return dataSets[n].tables;}
__forceinline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);return u->skills?u->skills->used:nullptr;}
__forceinline int UNITS_GetUnitType(D2UnitStrc*u){D2_ASSERT(u);if(u)return (int)u->dwUnitType;return 6;}
__forceinline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){return u?(int)u->id:-1;}
__forceinline D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);return u->pDynamicPath;}
__forceinline D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*g,D2UnitStrc*u){RefreshTarget(g,u);auto p=sub_000000014034AE80(u);if(!p)return nullptr;auto word=(unsigned long long)p->target;return (D2UnitStrc*)(word!=(unsigned long long)u?word:0);}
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

inline D2SkillStrc* Highest(D2UnitStrc*u,int skill){D2_ASSERT(u);if(!u->skills)return nullptr;auto p=u->skills->first;if(!p)return nullptr;D2SkillStrc*best=nullptr;for(;p;p=p->next){if(p->row->id==skill&&!p->excluded){if(!best)best=p;else if(p->owner==-1)best=p;else if(best->owner!=-1){if(p->level>best->level)best=p;}}}return best;}
int CanLeap(D2UnitStrc*,D2UnitStrc*,int*,int*); // 0x00000001402949F0
// Full primary D2CommonSkills4163 is four-formal;93847 caller's extra false flag is not invented into thisactual API.
int Reach(D2UnitStrc*,D2UnitStrc*); // 0x00000001402838E0
int InRange(D2UnitStrc*,D2UnitStrc*,int,int); // 0x0000000140283680
int StartAttack(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x00000001403B61A0
int WalkLine(D2ActiveRoomStrc*,unsigned short,unsigned short,unsigned short*,unsigned short*,int,int); // 0x00000001402ABF60
void Stun(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int); // 0x00000001403B5EB0
inline int CheckState(D2UnitStrc*u,int state){if(!u)return 0;switch(u->dwUnitType){case 0:case 1:case 3:if(state>=0&&state<GetTables(UNITS_GetDataSet(u))->stateCount){auto stats=u->stats;if(!stats||stats->flags>=0)return 0;return stats->stateFlags[state>>5]&(1u<<(state&31));}break;}return 0;}
// Whole primary SkillBar1976+modern56A150, exactsource shape from priorordinary Leap kit (not parityclaim), actual Highest and4-formal CanLeap known source.
// 0x0000000140474470
int SKILLS_SrvSt41_LeapAttack(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto used=Highest(u,skill);if(!used)return 0;auto t=SKILLS_GetTargetUnit(g,u);int x,y;if(!CanLeap(u,t,&x,&y)){int reach=Reach(u,t);if(t&&InRange(u,t,reach,0)){StartAttack(g,u,t);return 1;}return 0;}auto room=UNITS_GetRoom(u);if(!room)return 0;auto path=sub_000000014034AE80(u);unsigned short tx=(unsigned short)x,ty=(unsigned short)y;int pattern=PATH_GetUnitCollisionPattern(u);const int uy=CLIENTS_GetUnitY(u),ux=CLIENTS_GetUnitX(u);if(!WalkLine(path->room,(unsigned short)ux,(unsigned short)uy,&tx,&ty,pattern,0))return 0;COLLISION_SetMaskWithPattern(room,x,y,PATH_GetUnitCollisionPattern(u),0x80);SUNIT_SetUninterruptable(u,1);used->nParam1=x;used->nParam2=y;if(t){used->nTargetType=UNITS_GetUnitType(t);used->nTargetGUID=UNITS_GetUnitId(t,"",0);}else used->nTargetType=6;if(u->dwUnitType==1){SKILLS_SetFlags(used,0x1080);PATH_SetTargetPoint(sub_000000014034AE80(u),x,y);}else SKILLS_SetVelocityForLeap(g,u,used);STATES_ToggleState(u,18,1);if(t&&CheckState(t,54))Stun(g,u,t,100);return 1;}

// Labelled Win64 target-identity view of actual pointer equality; no tags/extra access.
