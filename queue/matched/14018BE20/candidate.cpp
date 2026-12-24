// Complete primary PlrSkills.cpp1214 StartStateOverlays, Items.cpp7482/7493 state-mask wrappers,
// OverlayTbls123 unsigned variant count, D2MOO D2Seed.h signed-bound power-of-two Limited.
#include "D2Assert.h"
struct Seed{unsigned low,high;};
struct Unit{char pad0[0x28];Seed seed;char pad30[0x18D];unsigned char version;};
struct States{short id,overlay[4],cast;char padC[8];unsigned char flags14;};
struct Record_140067400{char pad0[0xA8];unsigned count;};
struct Tables{char pad0[0x298];int stateCount;char pad2D4[0x34];unsigned*aura;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141D259C0
extern const int g_dwBitMasks[32]; // 0x141578EC0
States*sub_0000000140180910(unsigned char,int); // 0x140180910
// iblis: differs actual States44 overlays2/4/castA and current flag14 prefix, unchanged record identity.
Record_140067400*sub_0000000140067400(unsigned char,int); // 0x140067400
void sub_00000001400CAD10(Unit*,int,int,int,int,int,int); // 0x1400CAD10
// iblis: differs real modern seven input slots independently verified; all seven preserved, legacy final zero absent actual API.
void sub_00000001402554A0(Unit*,int,int); // 0x1402554A0
int sub_0000000140255A00(Unit*,const unsigned*); // 0x140255A00
// iblis: differs actual Unit pointer alias of source-known CheckStateMaskFlagsOnUnit and complete current two-slot call.
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline int OverlayId(short id){return id>=0?id:-1;}
__forceinline int AuraById(unsigned char v,int state){if(state>=0&&state<GetTables(v)->stateCount)return GetTables(v)->aura[state>>5]&g_dwBitMasks[state&31];return 0;}
__forceinline int AuraOnUnit(Unit*u){return sub_0000000140255A00(u,GetTables(Version(u))->aura);}
__forceinline unsigned Count(unsigned char v,int id){auto row=sub_0000000140067400(v,id);if(!row)return 0;return row->count;}
__forceinline Seed*GetSeed(Unit*u){D2_ASSERT(u);return &u->seed;}
__forceinline unsigned long long Roll(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->low=static_cast<unsigned>(n);s->high=static_cast<unsigned>(n>>32);return n;}
__forceinline unsigned Limited(Seed*s,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return static_cast<unsigned>(Roll(s))%maximum;return static_cast<unsigned>(Roll(s)&(maximum-1));}
// Exactly five actual retail assertion sites retained through dataset and seed wrappers.
// 0x14018BE20
void sub_000000014018BE20(Unit*u,int state){auto version=Version(u);auto row=sub_0000000140180910(version,state);if(!row||(row->flags14&0x10))return;int cast=OverlayId(row->cast),one=OverlayId(row->overlay[0]),two=OverlayId(row->overlay[1]);const int mask=AuraById(version,state);if(cast!=-1)cast+=Limited(GetSeed(u),Count(Version(u),cast));if(one!=-1)one+=Limited(GetSeed(u),Count(Version(u),one));if(two!=-1)two+=Limited(GetSeed(u),Count(Version(u),two));if(mask){sub_00000001402554A0(u,state,0);if(AuraOnUnit(u))cast=-1;sub_00000001402554A0(u,state,1);}if(cast!=-1){if(mask)sub_00000001400CAD10(u,cast,9,0,one,two,state);else sub_00000001400CAD10(u,cast,4,0,one,two,0);return;}if(one!=-1){if(mask)sub_00000001400CAD10(u,one,8,0,state,0,0);else sub_00000001400CAD10(u,one,3,0,0,0,0);}if(two!=-1){if(mask)sub_00000001400CAD10(u,two,8,0,state,0,0);else sub_00000001400CAD10(u,two,3,0,0,0,0);}}
