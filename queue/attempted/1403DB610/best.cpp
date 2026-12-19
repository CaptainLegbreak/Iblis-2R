#include "D2Assert.h"
struct Game;struct Stats{char gap[0x1C];int flags;char rest[0xB10];};struct Unit{int type,cls,id,mode;char gap10[0x78];Stats*stats;char gap90[0x98];unsigned flagsEx;char gap12C[0x91];unsigned char version;};struct State{char gap[0x12];unsigned char flags;};struct Tables{char gap[0x2D0];int count;};struct Slot{Tables*t;void*unused;};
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
__forceinline int Check(Unit*u,int state){if(u)switch(u->type){case 0:case 1:case 3:if(state>=0&&state<Count(DataSet(u)))return StatCheck(u,state);}return 0;}
__forceinline void StatToggle(Unit*u,int state,int set){if(u){auto s=u->stats;if(s&&s->flags<0){unsigned bit=1u<<(state&31);unsigned old=StateFlags(s)[state>>5]&bit;if(set)StateFlags(s)[state>>5]|=bit;else StateFlags(s)[state>>5]&=~bit;if(!old){if(!set)return;}else{if(set)return;}StateFlags(s)[(state>>5)+(Count(DataSet(u))+31)/32]|=bit;auto r=StateRecord(DataSet(u),state);if(r){if(set){if(r->flags&2)u->flagsEx|=8;}}}}}
__forceinline void Toggle(Unit*u,int state,int set){if(state>=0&&state<Count(DataSet(u))){StatToggle(u,state,set);Refresh(u);}}
// Full primary MonsterUnique1987 and States/StatsEx source, all actual modern input slots retained.
// 0x1403DB610
void sub_00000001403DB610(Game*g,Unit*u,int mod,int unique){if(!u||u->mode==0){sub_0000000140430830(g,u,551,1,1);Toggle(u,104,1);}}

