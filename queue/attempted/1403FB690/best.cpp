#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;short totalFrames;char p12[2];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Seed{unsigned low,high;};struct StatList;
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x28-0x18];Seed seed;char p30[8];union{DynamicPath*path;StaticPath*fixed;};char p40[0x88-0x40];StatList*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x124-0xF0];unsigned flags,flagsEx;int castId;char p130[0x158-0x130];Unit*next;char p160[0x1BD-0x160];unsigned char version;};
struct Game{char p0[0x106];unsigned char version;char p107[0x170-0x107];int frame;};
struct MissilesTxt{char p0[0x3A];short sub[3];char p40[0x5C-0x40];int param[5];};
struct Record_1400DD730;
Record_1400DD730* GetMissileRecord(unsigned char,int); // 0x1400DD730
Unit* GetServerUnit(Game*,int,int); // 0x1403772D0
// iblis: differs actual canonical Game/Unit source-supported prefix aliases.
int HandleCollision(Game*,Unit*); // 0x1403F17D0
// Primary MissMode.cpp ordinary collision/update wrapper remains opaque.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return (unsigned)u->classId;}
inline const MissilesTxt* MissileRecord(Game*g,Unit*u){return reinterpret_cast<const MissilesTxt*>(GetMissileRecord(g->version,ClassId(u)));}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return GetServerUnit(g,u->ownerType,u->ownerId);}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
inline int X(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
// Literal primary int-return nullable Skill getter (Cmn Missile.cpp187).
inline int Skill(Unit*u){if(u&&u->type==3&&u->missile)return u->missile->skill;return 0;}
inline int Level(Unit*u){if(u&&u->type==3&&u->missile)return u->missile->level;return 0;}
struct Skills{char p0[0x80];int auraLength;char p84[0xA2-0x84];short state;char pA4[0x190-0xA4];int calc[4];char p1A0[0x1BC-0x1A0];int param2;};struct Record_1401B7560;struct Object_1402019A0;
Record_1401B7560* GetSkills(unsigned char,int); // 0x14006CD90
int Evaluate(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct Tables{char p0[0x2D0];int states;};struct TableSlot{Tables*tables;void*unused;};extern TableSlot dataTables[4]; // 0x141E14C40
inline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return dataTables[v].tables->states;}
struct StateList{char p0[0x1C];unsigned flags;int state;float expires;};
struct Entry_140254A60;struct Unit_140254A60;
Entry_140254A60* GetState(Unit_140254A60*,int); // 0x140254A60
StateList* AllocState(unsigned,unsigned,int,int); // 0x140253420
using RemoveCallback=void(*)(unsigned char,Unit*,int,StateList*);
void RemoveStateAndRefresh(unsigned char,Unit*,int,StateList*); // 0x1403AEE60
void SetCallback(StateList*,RemoveCallback); // 0x140255AD0
void Merge(Unit*,StateList*,int); // 0x140253E30
void ToggleState(Unit*,int,int); // 0x14029D1C0
void AuraStats(Unit*,StateList*,const Skills*,int,int); // 0x140466D20
struct Unit140255130;
void SetGfxState(Unit140255130*,int); // 0x14029D440
void SetEvent(Game*,Unit*,int,int,void*,int,int,int); // 0x140336310
// True primary StatsEx.cpp1592 body; current D2R expiry representation is float24. No protected out-of-line routine is called or reconstructed.
inline void ExpireAt(StateList*list,int frame){if(list){if(frame>0)list->flags|=2;list->expires=(float)frame;}}
// Actual source nullable unit id/type accessor boundaries from CmnSkills.cpp and CmnMissile.cpp100.
inline int UnitId(Unit*u){return !u?-1:u->id;}
inline int UnitType(Unit*u){if(!u)return 6;return u->type;}
// non-original grouping of the real allocation/publication phase; no invented storage or clobbers.
inline bool CreateAuraList(Game*g,Unit*target,Unit*owner,const Skills*record,int timeout){const int id=UnitId(owner);const int type=UnitType(owner);auto next=AllocState(2,timeout,type,id);if(!next)return false;next->state=record->state;SetCallback(next,RemoveStateAndRefresh);Merge(target,next,1);ToggleState(target,record->state,1);return true;}
// Full primary MissMode.cpp1828 plus verified93847unpaired45EA30, anchored srvhit19.
// 0x00000001403FB690
int MISSMODE_SrvHit19_FingerMageSpider(Game*g,Unit*u,Unit*target){const int skill=Skill(u),level=Level(u);auto record=reinterpret_cast<const Skills*>(GetSkills(g->version,skill));if(!record)return 1;auto owner=Owner(g,u);if(!owner||!target||record->state<0||record->state>=StateCount(g->version))return 1;const int length=Evaluate(g->version,reinterpret_cast<Object_1402019A0*>(owner),record->auraLength,skill,level);const int timeout=(length<5?5:length)+g->frame;auto list=reinterpret_cast<StateList*>(GetState(reinterpret_cast<Unit_140254A60*>(target),record->state));if(!list&&!CreateAuraList(g,target,owner,record,timeout))return 1;AuraStats(target,list,record,skill,level);SetGfxState(reinterpret_cast<Unit140255130*>(target),record->state);ExpireAt(list,timeout);SetEvent(g,target,12,timeout,nullptr,0,0,0);return 3;}
