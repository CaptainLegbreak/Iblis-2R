// Complete primary Skills.cpp1539 RemoveStateAndRefreshPassives; current393180 callbackbinding and supplied213000.cpp17 prove modernfour-slot ABI.
#include "D2Assert.h"
struct D2GameStrc;struct StatList;
struct D2UnitStrc{int type;char gap4[8];int mode;char gap10[0xC8];D2GameStrc*game;char gapE0[0x44];unsigned flags,flagsEx;};
struct Unit;
extern const char g_00000001415F6C40[]; // 0x1415F6C40
// Canonical pre-existing file-tag object referenced by verified3B6710; content opaque (pinnedpagezero), no literal-content reconstruction claim.
void sub_00000001403C9CA0(void*,Unit*,int,int); // 0x1403C9CA0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
struct Unit_1401BCFE0;
int sub_000000014029D850(Unit_1401BCFE0*,int); // 0x14029D850
void Animation(D2UnitStrc*,const char*,int); // 0x14027FE50
void sub_000000014028F7C0(D2UnitStrc*,bool); // 0x14028F7C0
// iblis: differs completecurrentcallback publishes only DL=1 for actualsecondflag, proving byte ABI view versus weak older intcaller declaration; allTWOinputs retained and existing ordinary passive-refresh API remains opaque, no body/parity claim.
void sub_00000001403640F0(D2GameStrc*,D2UnitStrc*); // 0x1403640F0
inline int Dead(D2UnitStrc*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flagsEx&0x4000000)!=0;}}
// Non-original labelled physical Win64 adapter: COMPLETE matched3C9CA0 ignores its firstvoid*formal entirely. Native retains actualdataset CL for thisslot; byteview changes no read/behavior, preserves ALLfour inputs, canonicaldeclaration retained.
using EventUnregisterPhysical=void(*)(unsigned char,Unit*,int,int);
// 0x1403AEE60
void SKILLS_RemoveStateAndRefreshPassives(unsigned char version,D2UnitStrc*u,int state,StatList*list){D2_ASSERT(u);reinterpret_cast<EventUnregisterPhysical>(sub_00000001403C9CA0)(version,reinterpret_cast<Unit*>(u),1,state);if(!Dead(u)||!sub_000000014029D850(reinterpret_cast<Unit_1401BCFE0*>(u),state)){sub_000000014029D1C0((D2UnitStrc*)u, state, 0);Animation(u,g_00000001415F6C40,0);sub_000000014028F7C0(u,true);if(u&&u->type==0)sub_00000001403640F0(u->game,u);}}
