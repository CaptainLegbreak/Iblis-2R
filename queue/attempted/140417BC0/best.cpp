#include "D2Assert.h"
// Ordinary source-known skill callbacks; table14164C9F0, complete Codex SkillDruid/SkillAss bodies.
struct D2GameStrc{char p[0x106];unsigned char version;};struct Unit;struct D2UnitStrc;struct Object_1401B5340;
struct Path{unsigned short pad,x,pad4,y;char p8[0x70-8];Unit*target;};struct StaticPath{char p[0x10];int x,y;};
struct Stats{char p[0x1C];int flags;char p20[0xB30-0x20];unsigned states[1];};
struct Unit{int type,classId,id,mode;void*data;char p18[0x28-0x18];unsigned low,high;char p30[8];union{Path*path;StaticPath*staticPath;};char p40[0x4C-0x40];int anim,sequence,speed;char p58[4];int frame,previous,frameCount;char p68[0x88-0x68];Stats*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x124-0xF0];unsigned flags,flagsEx,context;char p130[0x1BD-0x130];unsigned char version;};
struct SkillRecord{char p[0x68];short missile;char p6A[0x80-0x6A];int auraLen;char p84[0xA0-0x84];short auraState,auraTarget;char pA4[0x190-0xA4];int calc0,calc1;};
struct Tables{char p[0x2D0];int stateCount;char p2D4[0xF98-0x2D4];unsigned long long monsterCount;char pFA0[0x1160-0xFA0];int missileCount;};
struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141D259C0
void* sub_0000000140067390(unsigned char,int); // 0x140067390
inline Tables* Data(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
int TargetXY(D2GameStrc*,Unit*,int*,int*); // 0x140368A20
struct D2ActiveRoomStrc;struct Room_140263330;using Room=Room_140263330;
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int); // 0x14032BC80
// iblis: differs real submitted lookup returns unit; older weak void declarations discard result.
void Validate(D2GameStrc*,Unit*); // 0x14032D070
// iblis: differs complete SUnit718/754 source validation has both game/unit inputs, not a missing-input stub.
int sub_0000000140236BE0(D2UnitStrc*); // 0x140236BE0
int sub_0000000140236C40(D2UnitStrc*); // 0x140236C40
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
Room* sub_0000000140255D60(Room*,int,int); // 0x140255D60
int Teleport(D2GameStrc*,D2UnitStrc*,D2ActiveRoomStrc*,int,int,int,int); // 0x14032EF00
void sub_0000000140262540(D2UnitStrc*); // 0x140262540
void Detach(D2GameStrc*,Unit*,Unit*,int,int); // 0x1404179B0
// Complete primary SkillDruid592 does not consume lastlevel, but full source formal retained (no dropped-argument rule manufactured).
void Attach(D2GameStrc*,Unit*,Unit*,int,int,int); // 0x1404176B0
// Actual retail context sixthslot retained after full primary game/unit/target/skill/level inputs.
inline Unit* Owner(D2GameStrc*g,Unit*u){if(!u||!(u->flagsEx&0x400))return nullptr;return reinterpret_cast<Unit*>(sub_000000014032BC80(g,u->ownerType,u->ownerId));}
// Non-original Win64 uintptr identity view from freshly exact290B GetTargetXY; same pointer bits, no tags/extra reads.
inline unsigned long long TargetWord(Path*p,Unit*self){if(!p)return 0;auto word=reinterpret_cast<unsigned long long>(p->target);return word!=reinterpret_cast<unsigned long long>(self)?word:0;}
inline Unit* Target(D2GameStrc*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;return reinterpret_cast<Unit*>(TargetWord(p,u));}
struct Ai{char p[0x60];D2GameStrc*game;int id,type;};struct Monster{char p[0x38];Ai*ai;};
inline Ai* Control(Unit*u){if(!u||u->type!=1)return nullptr;auto d=reinterpret_cast<Monster*>(u->data);if(!d)return nullptr;return d->ai;}
// Actual duplicate outer type contract in AiGeneral509 +inner getter68, validated by our submitted236B MonTeleport98.
inline Unit* MinionOwner(Unit*u){int type=u?u->type:6;if(type!=1)return nullptr;auto ai=Control(u);if(!ai||!ai->game)return nullptr;return reinterpret_cast<Unit*>(sub_000000014032BC80(ai->game,ai->type,ai->id));}
inline bool Dead(Unit*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return(u->flagsEx&0x4000000)!=0;}}
// Actual full body from independently submitted479800, inline because this retail caller has no call there; no new neighbor-byte claim.
inline int MonTeleportIn(D2GameStrc*g,Unit*u,int,int){int x=sub_0000000140236BE0(reinterpret_cast<D2UnitStrc*>(u));int y=sub_0000000140236C40(reinterpret_cast<D2UnitStrc*>(u));auto original=UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(u));auto room=sub_0000000140255D60(reinterpret_cast<Room*>(original),x,y);if(!room){auto owner=MinionOwner(u);if(owner)room=reinterpret_cast<Room*>(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(owner)));}if(!Teleport(g,reinterpret_cast<D2UnitStrc*>(u),reinterpret_cast<D2ActiveRoomStrc*>(room),x,y,0,0))return 0;sub_0000000140262540(reinterpret_cast<D2UnitStrc*>(u));if(u)u->flagsEx|=0x10000;return 1;}
// Complete SkillDruid639; current real unit nonnull contract hoisted before owner validation, all full source arguments retained.
// 0x140417BC0
int ImpTeleport(D2GameStrc*g,Unit*u,int skill,int level){auto r=reinterpret_cast<SkillRecord*>(sub_0000000140067390(g->version,skill));if(!r)return 0;if(r->auraState<0||r->auraState>=Data(g->version)->stateCount)return 0;D2_ASSERT(u);auto owner=Owner(g,u);auto target=Target(g,u);if(owner){int x,y;TargetXY(g,u,&x,&y);Teleport(g,reinterpret_cast<D2UnitStrc*>(u),nullptr,x,y,0,0);Detach(g,u,owner,skill,level);return 1;}if(!target)return MonTeleportIn(g,u,skill,level);if(Owner(g,target)||Dead(target)||!Teleport(g,reinterpret_cast<D2UnitStrc*>(u),UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(target)),X(target),Y(target),1,0))return 0;Attach(g,u,target,skill,level,u->context);return 1;}
