#include "D2Assert.h"
// Full SkillItem.cpp1676 timer algorithm. Modern physical views and local
// state/context changes are explicit; external gameplay implementations opaque.
struct Game;struct Unit;struct Room;struct StatList;
struct AI{char p0[0x38];unsigned short flags;char p3A[2];int ownerGuid,ownerType;char p44[0x1C];Game*game;int owner,type;};
struct Monster{char p0[0x20];unsigned char mods[9];char p29[0xF];AI*ai;};
struct Path{unsigned short p0,x,p4,y;char p8[8];int staticX,staticY;char p18[0xA7];unsigned char steps;};
struct SkillRow{short id;};struct Skill{SkillRow*row;Skill*next;char p10[0x34];int owner;};struct SkillList{Skill*first;char p8[0x10];Skill*used;};
struct Event{unsigned char type;char p1[0x37];Event*next;};
struct StatList{char p0[0x1C];int flags;};
struct Unit{int type,cls,id,mode;Monster*monster;char p18[0x20];Path*path;char p40[0x48];StatList*stats;char p90[0x70];SkillList*skills;char p108[0x1C];unsigned flags,flagsEx,context;int node;char p134[0x14];Event*events;char p150[8];Unit*next;char p160[0x5D];unsigned char version;};
struct Game{char p0[0x106];unsigned char version;char p107[0x65];unsigned context;unsigned frame;};
struct Record_1400670E0{char p0[0x68];short velocity;};struct Record_140067150{char p0[0x10B];unsigned char resurrect;};struct StateRecord{char p0[0x12];unsigned char flags;};
struct Tables{char p0[0x2D0];int stateCount;char p2D4[0xCC4];int monCount;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
struct SpawnArgs{Game*game;Room*room;void*area;int id,mode,guid,x,y,search;unsigned short flags;void*extra=nullptr;};static_assert(sizeof(SpawnArgs)==64,"actual64 request");
struct ModeChange{int mode;Unit*unit;Unit*target;int x,y;unsigned char direction,event;unsigned short u22;int velocity;unsigned char distance,done;unsigned short u2A;};
Record_1400670E0*sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
Record_140067150*sub_0000000140067150(unsigned char,int); // 0x0000000140067150
StateRecord*sub_0000000140180910(unsigned char,int); // 0x0000000140180910
void sub_0000000140224BB0(Unit*); // 0x0000000140224BB0
int sub_0000000140226030(Unit*); // 0x0000000140226030
Room*UNITS_GetRoom(Unit*); // 0x0000000140237CA0
int sub_000000014024D2D0(Unit*,int); // 0x000000014024D2D0
Room*COLLISION_GetRoomBySubTileCoordinates(Room*,int,int); // 0x0000000140255D60
void sub_0000000140262540(Unit*); // 0x0000000140262540
void sub_00000001402649E0(Room*,int,int,int,unsigned short); // 0x00000001402649E0
void sub_00000001402EB5B0(Game*,Event*); // 0x00000001402EB5B0
void sub_00000001402EC000(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
Unit**sub_000000014032BC10(int,Game*,unsigned); // 0x000000014032BC10
void sub_000000014032E850(Unit*,unsigned char,int); // 0x000000014032E850
void sub_000000014035F140(Game*,Unit*,int); // 0x000000014035F140
int sub_000000014038C4A0(Game*,ModeChange*,int); // 0x000000014038C4A0
void sub_000000014038CB80(Unit*,int,ModeChange*); // 0x000000014038CB80
void*Spawn(SpawnArgs*); // 0x00000001403E3D80
void sub_00000001403EAB20(Game*,Unit*,int,int); // 0x00000001403EAB20
void sub_00000001403F5EB0(Game*,Unit*,AI*,int); // 0x00000001403F5EB0
// Actual source-known modifier21 initializer pointer already referenced by this
// identified caller; retained opaque. No callback extraction/body inspection.
extern void(*g_Mod21Init)(Unit*,unsigned char,int); // 0x00000001419F2AF8
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
__forceinline int Type(Unit*u){if(u)return u->type;return 6;}
__forceinline int Guid(Unit*u){if(u)return u->id;return-1;}
__forceinline Unit*GetServerUnit(Game*g,int type,int id){D2_ASSERT(g);auto bucket=sub_000000014032BC10(type,g,id);if(bucket)for(auto u=*bucket;u;u=u->next)if(u->id==id)return u;return nullptr;}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
__forceinline AI*Control(Unit*u){if(Type(u)==1&&u->monster)return u->monster->ai;return nullptr;}
__forceinline void OwnerData(Game*g,Unit*u,int guid,int type){if(Type(u)==1){auto a=Control(u);a->owner=guid;a->flags&=0xFFFC;a->type=type;a->game=g;}}
__forceinline void OwnerGuid(Unit*u,Unit*owner){if(Type(u)==1){auto a=Control(u);a->ownerGuid=Guid(owner);a->ownerType=Type(owner);}}
__forceinline void DeleteEvents(Game*g,Unit*u,int type){for(auto e=u->events;e;){auto next=e->next;if(e->type==type)sub_00000001402EB5B0(g,e);e=next;}}
// Complete States/StatsEx dynamic-tail algorithm; no one-element fake array.
__forceinline unsigned*StateBits(StatList*p){return reinterpret_cast<unsigned*>(reinterpret_cast<char*>(p)+0xB30);}
__forceinline void EnableState(Unit*u,int state){if(state<0)return;D2_ASSERT(u);if(state<GetTables(u->version)->stateCount){auto p=u->stats;if(p&&p->flags<0&&state<511){unsigned long long index=static_cast<unsigned long long>(state)>>5;unsigned mask=1u<<(unsigned(state)&31);unsigned old=StateBits(p)[index];StateBits(p)[index]=old|mask;if(!(old&mask)){auto version=u->version;unsigned long long offset=(GetTables(version)->stateCount+31)/32;StateBits(p)[index+offset]|=mask;auto row=sub_0000000140180910(version,state);if(row&&(row->flags&2))u->flagsEx|=8;}}sub_0000000140262540(u);}}
__forceinline void Assign21(Unit*u){if(Type(u)!=1)return;auto m=u->monster;auto mods=m?m->mods:nullptr;if(!mods)return;for(int i=0;i<9;++i)if(!mods[i]){mods[i]=21;if(g_Mod21Init)g_Mod21Init(u,21,0);return;}}
__forceinline Skill*FindSkill(Unit*u,int id,int owner){if(!u->skills)return nullptr;for(auto s=u->skills->first;s;s=s->next)if(s->row->id==id&&s->owner==owner)return s;return nullptr;}
__forceinline void SetUsed(Unit*u,Skill*s){if(u->skills)u->skills->used=s;}
__forceinline void Step(Unit*u){D2_ASSERT(u->type!=5);if(u->path)u->path->steps=0;}
__forceinline unsigned NextContext(Game*g){unsigned old=g->context;unsigned next=old==0x7FFFFFFE?1:old+1;g->context=next;return next;}
// All seven original callback inputs retained, including unused event/source/damage.
// 0x000000014037D240
int SKILLITEM_TimerCallback_ReanimateMonster(Game*g,int unused,Unit*corpse,Unit*eventSource,void*damage,int monsterId,int ownerId){
 Unit*owner=nullptr;if(Type(corpse)==1)owner=GetServerUnit(g,0,ownerId);if(!owner)return 0;
 if(!sub_000000014024D2D0(corpse,0))return 0;
 // Current local eligible-corpse velocity check; the ordinary consume API above
 // establishes this live monster-record role, as its full primary implementation does.
 if(!sub_00000001400670E0(corpse->version,(short)corpse->cls)->velocity)return 0;
 if(monsterId<0||monsterId>=GetTables(g->version)->monCount)return 0;
 int x=X(corpse),y=Y(corpse);auto room=COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(corpse),x,y);if(!room)return 0;
 auto row=sub_0000000140067150(g->version,monsterId);if(!row)return 0;
 sub_00000001402649E0(UNITS_GetRoom(corpse),X(corpse),Y(corpse),sub_0000000140226030(corpse),0x8000);
 SpawnArgs args;args.guid=0;args.id=monsterId;args.mode=1;args.room=room;args.search=-1;args.game=g;args.area=nullptr;args.flags=74;args.x=x;args.y=y;auto pet=(Unit*)Spawn(&args);if(!pet)return 0;
 pet->flags|=0x0402000E;sub_00000001403F5EB0(g,pet,Control(pet),0);sub_000000014035F140(g,pet,0);OwnerData(g,pet,Guid(owner),Type(owner));OwnerGuid(pet,owner);
 DeleteEvents(g,pet,2);sub_00000001402EC000(g,pet,2,g->frame+25,nullptr,0,0,0);sub_000000014032E850(pet,2,0);pet->flags|=0x80000000u;EnableState(pet,96);Assign21(pet);sub_00000001402EC000(g,pet,7,g->frame+1500,nullptr,21,0,0);sub_00000001403EAB20(g,pet,0,owner->node);sub_0000000140224BB0(pet);
 if(row->resurrect==14){ModeChange mode;sub_000000014038CB80(pet,14,&mode);unsigned context=NextContext(g);SetUsed(pet,FindSkill(pet,158,-1));pet->context=context;Step(pet);mode.target=nullptr;mode.x=x;mode.y=y;sub_000000014038C4A0(g,&mode,0);}
 EnableState(pet,118);EnableState(corpse,173);return 1;
}
