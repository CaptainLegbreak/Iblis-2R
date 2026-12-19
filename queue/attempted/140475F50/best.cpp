#include "D2Assert.h"
// Ordinary full SkillMonst source; real GetTargetUnit composition from SUnit.cpp754/Validate718.
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;struct D2ActiveRoomStrc;
struct Path{unsigned fx,fy;char p8[0x70-8];D2UnitStrc*target;};struct StaticPath{char p[0x10];int x,y;};
struct D2UnitStrc{int type;char p4[0x38-4];union{Path*path;StaticPath*staticPath;};char p40[0x6A-0x40];unsigned char action;char p6B[0x124-0x6B];unsigned flags,flagsEx,context;};
struct SkillRecord{char p[0x68];short missile;char p6A[0x190-0x6A];int calc0,calc1;};
void* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
void Validate(D2GameStrc*,D2UnitStrc*); // 0x140378760
// iblis: differs complete source SUnit.cpp754 calls real ValidateTargetUnit with game/unit; weak one-formal declaration in matched46FF40 discarded physical unit slot.
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;return target!=u?target:nullptr;}
// Non-original inlining request for the real source coordinate accessors observed fully inlined in retail.
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return (unsigned short)(u->path->fx>>16);return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return (unsigned short)(u->path->fy>>16);return 0;}}
unsigned char sub_0000000140281230(D2UnitStrc*,int,int); // 0x140281230
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
struct Unit;int sub_00000001403B6880(Unit*,int,int,void*,int*,int*,int*); // 0x1403B6880
struct SpawnArgs_140430680{void*game;D2ActiveRoomStrc*room;void*owner;int id,mode,zero,x,y,value;unsigned short flags,unknown;unsigned unknown2;void*extra;};
void* sub_000000014042FF30(SpawnArgs_140430680*); // 0x14042FF30
extern const unsigned char EightWay[]; // 0x141728C80
extern const unsigned char LayDirections[8]; // 0x141733FF8
extern const signed char DirectionX[]; // 0x141728C60
extern const signed char DirectionY[]; // 0x141728CC0
// Source legacy int level occupies physical fourthslot whose modern canonical type is opaque void*. Preserve full low32 bits explicitly; no argument omission.
// 0x140475F50
int MaggotLay(D2GameStrc*g,D2UnitStrc*u,int skill,int level){if(!sub_000000014006CD90(g->version,skill))return 0;int mode;int id=sub_00000001403B6880(reinterpret_cast<Unit*>(u),1,skill,reinterpret_cast<void*>((unsigned long long)(unsigned)level),&mode,nullptr,nullptr);if(id<0)return 0;auto target=Target(g,u);if(!target)return 0;auto direction=sub_0000000140281230(u,X(target),Y(target));unsigned index=EightWay[direction]&7;auto lay=LayDirections[index];int dx=DirectionX[lay],dy=DirectionY[lay];int x=X(u)+dx;int y=Y(u)+dy;u->action=0;SpawnArgs_140430680 p;p.mode=mode;p.zero=0;p.id=id;p.extra=nullptr;p.room=UNITS_GetRoom(u);p.value=-1;p.flags=0;p.game=g;p.owner=nullptr;p.x=x;p.y=y;auto summon=static_cast<D2UnitStrc*>(sub_000000014042FF30(&p));if(!summon)return 0;summon->flags|=0x4000000;return 1;}
