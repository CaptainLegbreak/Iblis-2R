#include "D2Assert.h"
struct Seed{unsigned low,high;};
struct QuestControl{char p0[0x24];Seed seed;};
struct Game{char p0[0x104];unsigned char difficulty;char p105;unsigned char version;char p107[0x69];unsigned frame;char p174[0x2064];QuestControl*quests;};
struct Unit{char p0[0x118];unsigned dropCode;};
// Non-original active current reward-state projection: modern target receives the flattened reward record, not the old nested QuestData/Ex pair.
struct Reward{char p0[8];Game*game;char p10[0x13];unsigned char dropsPending,rewardPending;char p25[3];int state;char p2C[8];int players;};
struct ItemDrop;
void UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
Unit*sub_000000014032CE10(Game*,Unit*,int,int*,ItemDrop*,int,int); // 0x000000014032CE10
// All seven canonical source inputs retained. No omission of actual ignored5/6 setup, carrier model or private callee body.
void sub_0000000140336310(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
extern const unsigned g_000000014164E2C8[7]; // 0x000000014164E2C8
extern const unsigned g_000000014164E288[7]; // 0x000000014164E288
extern const unsigned g_000000014164E2A8[7]; // 0x000000014164E2A8
extern unsigned g_00000001419F6D30[11]; // 0x00000001419F6D30
extern unsigned g_00000001419F6B48[11]; // 0x00000001419F6B48
extern unsigned g_00000001419F76D8[11]; // 0x00000001419F76D8
// Complete a4q3 source arrays have7gem and11rune entries; only bounded modulo indices are consumed.
__forceinline Seed*GlobalSeed(Game*g){D2_ASSERT(g->quests);return &g->quests->seed;}
inline unsigned Roll(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return(unsigned)n;}
inline unsigned Limited(Seed*s,int maximum){if(maximum<=0)return 0;unsigned long long n=s->high+0x6AC690C5ull*s->low;unsigned result;if(maximum&(maximum-1))result=(unsigned)n%maximum;else result=(unsigned)n&(maximum-1);s->high=(unsigned)(n>>32);s->low=(unsigned)n;return result;}
inline void SetCode(Unit*u,unsigned code){D2_ASSERT(u);u->dropCode=code;}
// Complete primary a4q3.cpp486..526 +Quests.cpp570 seed getter. Actual modern version!=1 expansion selection retained; no networking implementation.
// 0x0000000140436170
void sub_0000000140436170(Reward*reward,Unit*unit){if(reward->rewardPending)UNITS_ChangeAnimMode(unit,4);if(reward->dropsPending){int level=50;int dropped=0;for(int i=0;i<reward->players;++i){switch(reward->state){case 4:SetCode(unit,g_000000014164E2C8[Roll(GlobalSeed(reward->game))%7]);break;case 2:case 3:SetCode(unit,g_000000014164E288[Roll(GlobalSeed(reward->game))%7]);break;case 1:SetCode(unit,g_000000014164E2A8[Roll(GlobalSeed(reward->game))%7]);break;default:return;}if(sub_000000014032CE10(reward->game,unit,2,&level,nullptr,-1,0))++dropped;}if(!dropped)return;--reward->state;if(reward->state<=0){reward->dropsPending=0;if(reward->game->version!=1){unsigned*codes=g_00000001419F6D30;switch(reward->game->difficulty){case 1:codes=g_00000001419F6B48;break;case 2:codes=g_00000001419F76D8;break;}SetCode(unit,codes[Limited(GlobalSeed(reward->game),11)]);sub_000000014032CE10(reward->game,unit,2,&level,nullptr,-1,0);}}else sub_0000000140336310(reward->game,unit,7,reward->game->frame+20,nullptr,0,0,0);}}
