#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;short totalFrames;char p12[2];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x38-0x18];union{DynamicPath*path;StaticPath*fixed;};char p40[0xE8-0x40];int ownerType,ownerId;char pF0[0x128-0xF0];unsigned flagsEx;int castId;char p130[0x158-0x130];Unit*next;};
struct Game{char p0[0x106];unsigned char version;};
struct MissilesTxt{char p0[0x3A];short sub[3];char p40[0x5C-0x40];int param[3];};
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
inline int Skill(Unit*u){if(u&&u->type==3&&u->missile)return u->missile->skill;return 0;}
inline int Level(Unit*u){if(u&&u->type==3&&u->missile)return u->missile->level;return 0;}
// Actual152B parameter record; loops44 and castId68 independently supported by verified93847.
struct MissileParams{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char p48[0x20];int castId;char p6C[0x2C];};
static_assert(sizeof(MissileParams)==0x98,"actual creation record");
Unit* CreateMissile(Game*,MissileParams*); // 0x140407790
// Source comparison: ordinary C++14 candidate.
// Full primary MissMode.cpp5041 and supported verified93847unpaired45A080, srvdo table23/24.
// 0x00000001403F4F90
int MISSMODE_SrvDo23_24_SuccFireBall_FirestormMaker(Game*g,Unit*u){auto record=MissileRecord(g,u);if(!record||!record->sub[0])return 2;if(NewSubtile(Path(u))){MissileParams p={};p.flags=1;if(record->param[0]>0){p.flags=9;p.loops=record->param[0];}p.owner=Owner(g,u);p.x=X(u);p.y=Y(u);// non-original: paired actual getter view, with explicitly qualified reads of the existing missile-data pointer to retain their distinct load phases. No volatile stores.
int level=0;if(u->type==3){auto d=*reinterpret_cast<MissileData*volatile*>(&u->missile);p.skill=d?d->skill:0;d=*reinterpret_cast<MissileData*volatile*>(&u->missile);if(d)level=d->level;}else p.skill=0;p.level=level;p.castId=u->castId;p.missile=record->sub[0];CreateMissile(g,&p);}return HandleCollision(g,u);}
