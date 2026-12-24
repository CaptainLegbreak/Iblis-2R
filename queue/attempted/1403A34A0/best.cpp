#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;short totalFrames;char p12[2];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Seed{unsigned low,high;};struct StatList;
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x28-0x18];Seed seed;char p30[8];union{DynamicPath*path;StaticPath*fixed;};char p40[0x88-0x40];StatList*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x124-0xF0];unsigned flags,flagsEx;int castId;char p130[0x158-0x130];Unit*next;char p160[0x1BD-0x160];unsigned char version;};
struct Game{char p0[0x106];unsigned char version;char p107[0x170-0x107];int frame;};
struct MissilesTxt{char p0[0x46];short hit[4];char p4E[0x70-0x4E];int hitParam[3];};
struct Record_1400C5F30;
Record_1400C5F30* GetMissileRecord(unsigned char,int); // 0x1400C5F30
Unit* GetServerUnit(Game*,int,int); // 0x14032BC80
// iblis: differs actual canonical Game/Unit source-supported prefix aliases.
int HandleCollision(Game*,Unit*); // 0x140399200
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
struct Skills{char p0[0x70];unsigned filter;char p74[0x84-0x74];int rangeCalc;char p88[0x190-0x88];int calc[4];};struct Record_1401B7560;struct Object_1401B5340;struct Skill;
Record_1401B7560* GetSkills(unsigned char,int); // 0x140067390
int Evaluate(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
bool sub_0000000140361200(Game*,Object_1401B5340*,struct Skill*,int,int); // 0x140361200
struct D2ActiveRoomStrc;struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
struct Location{D2ActiveRoomStrc*room;int x,y;};
using AuraCallback=int(*)(void*,Unit*);
// non-original physical retail entry model: the proven16B room/XY value is passed indirectly by Win64; source callback/payload/filter roles remain unchanged. Old outer file/line arguments are absent from this inner entry.
void Iterate(Game*,Unit*,Location,int,unsigned,AuraCallback,const void*,int); // 0x1403612D0
inline bool Delayed(Game*g,Unit*u,const Skills*s,int id,int level){return sub_0000000140361200(g,reinterpret_cast<Object_1401B5340*>(u),reinterpret_cast<struct Skill*>(const_cast<Skills*>(s)),id,level);}
struct FuryParams{Unit*owner;Unit*origin;int skill,level,castId,limit,missile;};static_assert(sizeof(FuryParams)==40,"actual40B callback capture");
int LightningFuryCallback(void*,Unit*); // 0x1403A3350
// Full primary MissMode.cpp2115 +verified93847unpaired45EC20, anchored srvhit20.
// 0x00000001403A34A0
int MISSMODE_SrvHit20_LightningFury(Game*g,Unit*u,Unit*target){auto record=MissileRecord(g,u);if(!record||record->hit[0]<0)return 1;const int skill=Skill(u),level=Level(u);auto skills=reinterpret_cast<const Skills*>(GetSkills(g->version,skill));if(!skills)return 1;auto owner=Owner(g,u);if(!owner)return 1;int x=X(u),y=Y(u);int range=record->hitParam[0];if(range<=0){range=Evaluate(g->version,reinterpret_cast<Object_1401B5340*>(owner),skills->rangeCalc,skill,level);if(range<1)range=1;}int limit=record->hitParam[1];if(limit<=0){limit=Evaluate(g->version,reinterpret_cast<Object_1401B5340*>(owner),skills->calc[0],skill,level);if(limit<1)limit=1;}unsigned filter=skills->filter;if(!filter)filter=0xA783;// non-original aggregate construction of exactly the observed callback capture, no additional fields/storage.
FuryParams params={owner,u,skill,level,u->castId,limit,record->hit[0]};if(!sub_0000000140361200(g,reinterpret_cast<Object_1401B5340*>(owner),reinterpret_cast<struct Skill*>(const_cast<Skills*>(skills)),skill,level)){// Existing known CastId+12C field; current code stores/restores it directly. No old unknown helper called or reconstructed.
int previous=owner->castId;owner->castId=u->castId;Location location={UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(owner)),x,y};Iterate(g,owner,location,range,filter,LightningFuryCallback,&params,1);owner->castId=previous;}return 3;}
