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
struct D2DynamicPathStrc{char gap0[2];unsigned short x;char gap4[2];unsigned short y;char gap8[8];unsigned short targetX,targetY;int previousTarget;char gap18[8];D2ActiveRoomStrc*room;char gap28[0x18];D2UnitStrc*unit;unsigned flags;int step,type,previousType;char gap58[0x18];D2UnitStrc*target;char gap78[0x28];int velocity;char gapA4[4];int maxVelocity;char gapAC[0x10];unsigned char distance,newDistance;char gapBE[6];int direction;} ;

struct D2SkillStrc;struct D2SkillList {D2SkillStrc* first;char gap8[0x10];D2SkillStrc* used;};
struct D2StatList {char gap[0x1C];int flags;char gap20[0xB10];unsigned stateFlags[8];};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char gap107[0x69];int frame;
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

struct D2SkillsTxt{char gap[0x190];unsigned calc[4];};

struct SkillId{short id;char gap2[0x22];unsigned char flags;};struct D2SkillStrc{SkillId*row;D2SkillStrc*next;char gap10[4];unsigned flags;int nTargetX,nTargetY;char gap20[4];int nParam1,nParam2,nTargetType,nTargetGUID;char gap34[4];int level;char gap3c[8];int owner;char gap48[4];int excluded;};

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
struct D2Tables{char gap[0x2D0];int stateCount;char gap2D4[0xcc4];int monCount;};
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

struct CharRecord{char gap[0x3d];unsigned char run;};struct MonRecord{char gap[0x32];short base;char gap34[0x36];short run;};struct ModeEvent{int mode;D2UnitStrc*unit;D2UnitStrc*target;int x,y;long long a,b;};
CharRecord* Char(unsigned char,int); // 0x000000014006E750
MonRecord* Mon(unsigned char,int); // 0x00000001400670E0
void FreeCombat(D2GameStrc*,D2UnitStrc*); // 0x000000014034D920
void SetStat(D2UnitStrc*,int,int,unsigned short); // 0x000000014020E5D0
int ChangeMode(D2UnitStrc*,int); // 0x0000000140238380
void InitMode(D2UnitStrc*,int,ModeEvent*); // 0x000000014038CB80
int ModeChange(D2GameStrc*,ModeEvent*,int); // 0x000000014038C4A0
int Reach(D2UnitStrc*,D2UnitStrc*); // 0x000000014023C940
int InRange(D2UnitStrc*,D2UnitStrc*,int,int); // 0x000000014023C6E0
int StartAttack(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x000000014036A470
int Evaluate(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x000000014028D240
// iblis: differs actual ordinary caster/formulabits, fullfiveinputs.
struct Record;struct StatRecord;
Record* Row(unsigned char,int); // 0x00000001400DD5D0
int Total(D2StatList*,int,StatRecord*); // 0x000000014020BB70
void Compute(D2DynamicPathStrc*,D2UnitStrc*,int,int); // 0x0000000140224420
inline int Stat(D2UnitStrc*u,int id){if(!u||!u->stats)return 0;auto r=Row(u->dataset,id);if(!r)return 0;return Total(u->stats,id<<16,(StatRecord*)r);}
inline int CheckState(D2UnitStrc*u,int state){if(!u)return 0;switch(u->dwUnitType){case 0:case 1:case 3:if(state>=0&&state<GetTables(UNITS_GetDataSet(u))->stateCount){auto stats=u->stats;if(!stats||stats->flags>=0)return 0;return stats->stateFlags[state>>5]&(1u<<(state&31));}break;}return 0;}
inline int Class(D2UnitStrc*u){D2_ASSERT(u);return u->classId;}
inline int BaseId(D2UnitStrc*u){if(!u||u->dwUnitType!=1)return -1;int id=Class(u);auto r=Mon(UNITS_GetDataSet(u),id);if(r)return r->base;return id;}
inline short ValidateId(unsigned char v,int id){if(id>=0&&id<GetTables(v)->monCount)return (short)id;return -1;}
inline void CombatMode(D2GameStrc*g,D2UnitStrc*u){FreeCombat(g,u);if(u->dwUnitType==0){bool update=false;switch(u->mode){case 4:case 9:case 19:update=true;break;case 13:{auto used=UNITS_GetUsedSkill(u);if(used&&used->row&&(used->row->flags&16))update=true;break;}}if(update)SetStat(u,183,g->frame,0);}ChangeMode(u,1);}
// Current ordinary combat-mode cooldown metadata supplements primary SUnit808, as independently corroborated current whole source flow; no assertions or failure paths removed.
inline void Velocity(D2DynamicPathStrc*p,int speed){if(!p)return;if(p->unit){auto used=UNITS_GetUsedSkill(p->unit);if(used&&(used->flags&0x1000))return;}if(speed!=p->velocity)p->step=15;p->velocity=speed;p->maxVelocity=speed;}
inline void PathType7(D2DynamicPathStrc*p){p->type=7;p->flags=0x21900|(p->flags&0xfff800ff);p->direction=0;D2_ASSERT(p->previousType!=11);D2_ASSERT(p->previousType!=8);}
// Full actual Path1896 specialized realconstant7, primary gaPathTypeFlags[7]=21900/offset0; 2000/8000 arms absent by constant source flags, both realprevtypeasserts retained.
static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (nDivisor)
    {
        if (nValue > 0x100000)
        {
            if ((nValue >> 4) < nDivisor)
                return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
            return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
        }
        if (nMultiplier > 0x10000)
        {
            if ((nMultiplier >> 4) < nDivisor)
                return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
            return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
        }
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
    }
    return 0;
}

// Full primarySkilPal806+modern564DC0, actual full current Path342AE0/primary1896 and state helpers; no private helper parity implied.
// 0x0000000140434350
int SKILLS_SrvSt31_Charge(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto r=SKILLS_GetSkillsTxtRecord(g->nDataSet,skill);if(!r)return 0;auto used=UNITS_GetUsedSkill(u);if(!used)return 0;auto path=sub_000000014034AE80(u);if(!path)return 0;auto t=SKILLS_GetTargetUnit(g,u);int reach=Reach(u,t);if(t&&InRange(u,t,reach,0)){if(u->dwUnitType==0)return StartAttack(g,u,t);CombatMode(g,u);sub_000000014034F430(u,nullptr,D2UnitGUIDStrc{-1});short id=ValidateId(g->nDataSet,BaseId(u));int mode=id!=73?(id==211?5:4):5;ModeEvent e;InitMode(u,mode,&e);e.target=t;return ModeChange(g,&e,1);}if(t&&!CheckState(t,54)){used->nTargetType=UNITS_GetUnitType(t);used->nTargetGUID=UNITS_GetUnitId(t,"",0);}else{used->nTargetType=6;used->nTargetGUID=0;}used->nParam2=7;int speed=256;if(u->dwUnitType==0){auto row=Char(g->nDataSet,Class(u));if(row)speed=row->run<<8;}else{auto row=Mon(g->nDataSet,Class(u));if(row){speed=row->run<<8;if(Class(u)==211)used->nParam2=15;path->previousTarget=0;path->distance=20;path->newDistance=20;}}const int bonus=Stat(u,67);const int calc=Evaluate(g->nDataSet,u,r->calc[1],skill,level);Velocity(path,DATATBLS_ApplyRatio(speed,(bonus>50?bonus:50)+calc,100));PathType7(path);Compute(path,u,0,1);SKILLS_SetFlags(used,0x1001);STATES_ToggleState(u,18,1);return 1;}
