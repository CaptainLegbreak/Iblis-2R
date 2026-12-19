#include "D2Assert.h"
struct Game{char gap[0x170];unsigned frame;};struct AI{char gap[0x60];Game*game;int ownerId,ownerType;};struct Monster{char gap[0x38];AI*ai;};struct Stats{char gap[0x1C];int flags;char rest[0xB10];};struct Unit{int type,cls,id,mode;Monster*monster;char gap18[0x70];Stats*stats;char gap90[0x94];unsigned flags,flagsEx;char gap12C[0x91];unsigned char version;};struct State{char gap[0x12];unsigned char flags;};struct Tables{char gap[0x2D0];int count;};struct Slot{Tables*t;void*unused;};
extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual sixteen-byte data slots and DWORD statecount2D0.
State*StateRecord(unsigned char,int); // 0x1401B75D0
// iblis: differs actual state record consumed byte12.
void Refresh(Unit*); // 0x1402AA2B0
// iblis: differs equivalent actual Unit identity, partial view.
void*sub_0000000140430830(Game*,Unit*,int,int,int); // 0x140430830
// iblis: differs equivalent actual Game/Unit identity, full actual five-formal spawn wrapper.
__forceinline unsigned* StateFlags(Stats*s){return reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(s)+0xB30);} // non-original view of actual variable tail state flags, no assumed fixed extent.
__forceinline unsigned char DataSet(Unit*u){D2_ASSERT(u);if(u)return u->version;return 0;}
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->count;}
__forceinline int StatCheck(Unit*u,int state){if(!u)return 0;auto s=u->stats;if(!s)return 0;if(s->flags>=0)return 0;return StateFlags(s)[state>>5]&(1u<<(state&31));}
inline unsigned Type(Unit*);
__forceinline int Check(Unit*u,int state){if(u)switch(Type(u)){case 0:case 1:case 3:if(state>=0&&state<Count(DataSet(u)))return StatCheck(u,state);}return 0;}
__forceinline void StatToggle(Unit*u,int state,int set){if(u){auto s=u->stats;if(s&&s->flags<0){unsigned bit=1u<<(state&31);unsigned old=StateFlags(s)[state>>5]&bit;if(set)StateFlags(s)[state>>5]|=bit;else StateFlags(s)[state>>5]&=~bit;if(!old){if(!set)return;}else{if(set)return;}StateFlags(s)[(state>>5)+(Count(DataSet(u))+31)/32]|=bit;auto r=StateRecord(DataSet(u),state);if(r){if(set){if(r->flags&2)u->flagsEx|=8;}}}}}
__forceinline void Toggle(Unit*u,int state,int set){if(state>=0&&state<Count(DataSet(u))){StatToggle(u,state,set);Refresh(u);}}

struct ModeChange{int mode;Unit*unit;Unit*target;int x,y;unsigned char direction,event;unsigned short unk22;int velocity;unsigned char distance,done;unsigned short unk2A;};
void sub_00000001403E5120(Unit*,int,ModeChange*); // 0x1403E5120
// iblis: differs equivalent actual Unit and full actual48B output structure.
void sub_00000001403E4A40(Game*,ModeChange*,int); // 0x1403E4A40
// iblis: differs equivalent actual Game and48B ModeChange.
Unit*sub_00000001403772D0(Game*,int,int); // 0x1403772D0
// iblis: differs equivalent actual Unit/Game identity.
void sub_00000001403632B0(Game*,Unit*,int,int); // 0x1403632B0
// iblis: differs equivalent actual Game/Unit identities, source-known pet removal API.
// Full primary PlayerPets RemovePet role, all actual four inputs retained, no helperbody claim.
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x140336780
// iblis: differs equivalent actual Game/Unit identities and unsigned frame bits.
inline unsigned Type(Unit*u){if(u)return u->type;return 6;}
inline int Dead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;if(Type(u)==0)return u->mode==0||u->mode==17;if(Type(u)==1)return u->mode==0||u->mode==12;return(u->flagsEx&0x4000000)!=0;}
inline Unit*Owner(Unit*u){if(u&&u->type==1&&u->monster){auto a=u->monster->ai;if(a&&a->game)return sub_00000001403772D0(a->game,a->ownerType,a->ownerId);}return nullptr;}
// Full source MonsterUnique1803; actual ModeChange helper initializes complete48B, no redundant input initialization needed.
// 0x1403DA8E0
void sub_00000001403DA8E0(Game*g,Unit*u,unsigned char mod,int unique){if(Dead(u))return;if(Check(u,54))EVENT_SetEvent(g,u,7,g->frame+3,mod,0,0);else{Unit*owner=Owner(u);if(!owner||owner->type!=0){ModeChange info;sub_00000001403E5120(u,0,&info);sub_00000001403E4A40(g,&info,1);}else sub_00000001403632B0(g,owner,u?u->id:-1,1);}}

