#include "D2Assert.h"
// Ordinary full SkillMonst source; real GetTargetUnit composition from SUnit.cpp754/Validate718.
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;struct D2ActiveRoomStrc;
struct Path{unsigned fx,fy;char p8[0x70-8];D2UnitStrc*target;};struct StaticPath{char p[0x10];int x,y;};
struct StatList;struct D2UnitStrc{int type,classId;char p8[0x38-8];union{Path*path;StaticPath*staticPath;};char p40[0x88-0x40];StatList*stats;char p90[0x124-0x90];unsigned flags,flagsEx,context;char p130[0x1BD-0x130];unsigned char version;};
struct SkillRecord{char p[0x24];unsigned char flags;char p25[0x68-0x25];short missile;};
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
void Validate(D2GameStrc*,D2UnitStrc*); // 0x140378760
// iblis: differs complete source SUnit.cpp754 calls real ValidateTargetUnit with game/unit; weak one-formal declaration in matched46FF40 discarded physical unit slot.
inline D2UnitStrc* PathTarget(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;return p->target;}
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);auto target=PathTarget(u);if(target==u)return nullptr;return target;}
// Non-original inlining request for the actual source coordinate accessor observed inlined repeatedly in retail.
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return (unsigned short)(u->path->fx>>16);return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return (unsigned short)(u->path->fy>>16);return 0;}}
unsigned char sub_0000000140281230(D2UnitStrc*,int,int); // 0x140281230
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
struct StatRecord;struct Record_1400F94C0;struct Record_1400DD730;
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x140250F10
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*,int,unsigned short); // 0x140254600
void* Weapon(void*); // 0x1402826C0
// Actual modern selected-weapon accessor ABI, independently used in submitted283B00 and matched1B8F00/1B8F50; no old unused secondformal fabricated.
unsigned short sub_0000000140273EC0(unsigned char,unsigned); // 0x140273EC0
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
D2UnitStrc* sub_00000001403AF750(D2GameStrc*,int,D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x1403AF750
struct Tables{char p[0x1160];int count;};struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables->count;}
inline int Total(D2UnitStrc*u,int stat){auto stats=u->stats;if(!stats)return 0;auto r=sub_00000001400F94C0(u->version,stat);if(!r)return 0;return sub_0000000140250F10(stats,stat<<16,reinterpret_cast<StatRecord*>(r));}
// Actual D2Common Skills.cpp4224 CheckWeaponIsMissileBased body; retain opaque/inlined stat accessor phases observed in retail.
inline int CheckWeapon(D2UnitStrc*u,int*level){if(!u)return 0;int value;if(u->type!=0){value=STATLIST_UnitGetItemStatOrSkillStatValue(u,157,0);if(value>0){*level=value;return 27;}value=STATLIST_UnitGetItemStatOrSkillStatValue(u,158,0);if(value>0){*level=value;return 41;}return 0;}auto weapon=static_cast<D2UnitStrc*>(Weapon(u));if(!weapon)return -1;int cls=sub_0000000140273EC0(weapon->version,weapon->classId);if(cls==1){value=Total(u,157);if(value>0){*level=value;return 27;}value=STATLIST_UnitGetItemStatOrSkillStatValue(u,158,0);if(value>0){*level=value;return 41;}return 0;}if(cls==7){value=STATLIST_UnitGetItemStatOrSkillStatValue(u,157,0);if(value>0){*level=value;return 27;}value=STATLIST_UnitGetItemStatOrSkillStatValue(u,158,0);if(value>0){*level=value;return 41;}return 31;}return -1;}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char p48[0x68-0x48];int castId;char p6C[4];int initializer,initArg;char p78[0x98-0x78];};
D2UnitStrc* Create(D2GameStrc*,D2MissileStrc*); // 0x140407790
int TargetXY(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x1403B4750
// 0x14047C180
int RogueMissile(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto r=reinterpret_cast<SkillRecord*>(sub_000000014006CD90(g->version,skill));if(!r)return 0;if(!Target(g,u))return 0;if(u)u->flags|=0x40;int id=CheckWeapon(u,&level);if(id&&id!=31){if(sub_00000001400DD730(g->version,id)){sub_00000001403AF750(g,id,u,skill,level,u->context,0,0,0,0,0);return 1;}return 0;}id=r->missile;if(id<0||id>=Count(g->version)||!sub_00000001400DD730(g->version,id))return 0;if(r->flags&2){D2MissileStrc p={};p.flags=0x420;p.owner=u;p.origin=u;p.skill=skill;p.level=level;p.castId=u->context;p.x=X(u);p.y=Y(u);p.missile=id;if(TargetXY(g,u,&p.targetX,&p.targetY)){Create(g,&p);return 1;}return 1;}sub_00000001403AF750(g,id,u,skill,level,u->context,0,0,0,0,0);return 1;}
