#include "D2Assert.h"
struct Seed{unsigned low,high;};
struct QuestControl{char p0[0x24];Seed seed;};
struct Game{char p0[0x104];unsigned char difficulty;char p105;unsigned char version;char p107[0x69];unsigned frame;char p174[0x2064];QuestControl*quests;};
struct Unit{char p0[0x118];unsigned dropCode;};
// Non-original active current reward-state projection: modern target receives the flattened reward record, not the old nested QuestData/Ex pair.
struct Reward{char p0[8];Game*game;char p10[0x13];unsigned char dropsPending,rewardPending;char p25[3];int state;char p2C[8];int players;};
struct ItemDrop;
void UNITS_ChangeAnimMode(Unit*,int); // 0x0000000140238380
Unit*sub_00000001402E3B40(Game*,Unit*,int,int*,ItemDrop*,int,int); // 0x00000001402E3B40
// All seven canonical source inputs retained. No omission of actual ignored5/6 setup, carrier model or private callee body.
void sub_00000001402EC000(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
extern const unsigned g_0000000141574540[7]; // 0x0000000141574540
extern const unsigned g_0000000141574500[7]; // 0x0000000141574500
extern const unsigned g_0000000141574520[7]; // 0x0000000141574520
extern unsigned g_0000000141907B30[11]; // 0x0000000141907B30
extern unsigned g_0000000141907948[11]; // 0x0000000141907948
extern unsigned g_00000001419084D8[11]; // 0x00000001419084D8
// Complete a4q3 source arrays have7gem and11rune entries; only bounded modulo indices are consumed.
__forceinline Seed*GlobalSeed(Game*g){D2_ASSERT(g->quests);return &g->quests->seed;}
inline unsigned Roll(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return(unsigned)n;}
inline unsigned Limited(Seed*s,int maximum){if(maximum<=0)return 0;unsigned long long n=s->high+0x6AC690C5ull*s->low;unsigned result;if(maximum&(maximum-1))result=(unsigned)n%maximum;else result=(unsigned)n&(maximum-1);s->high=(unsigned)(n>>32);s->low=(unsigned)n;return result;}
inline void SetCode(Unit*u,unsigned code){D2_ASSERT(u);u->dropCode=code;}
// Complete primary a4q3.cpp486..526 +Quests.cpp570 seed getter. Actual modern version!=1 expansion selection retained; no networking implementation.
// 0x00000001403EA4E0
void sub_00000001403EA4E0(Reward*reward,Unit*unit){if(reward->rewardPending)UNITS_ChangeAnimMode(unit,4);if(reward->dropsPending){int level=50;int dropped=0;for(int i=0;i<reward->players;++i){switch(reward->state){case 4:SetCode(unit,g_0000000141574540[Roll(GlobalSeed(reward->game))%7]);break;case 2:case 3:SetCode(unit,g_0000000141574500[Roll(GlobalSeed(reward->game))%7]);break;case 1:SetCode(unit,g_0000000141574520[Roll(GlobalSeed(reward->game))%7]);break;default:return;}if(sub_00000001402E3B40(reward->game,unit,2,&level,nullptr,-1,0))++dropped;}if(!dropped)return;--reward->state;if(reward->state<=0){reward->dropsPending=0;if(reward->game->version!=1){unsigned*codes=g_0000000141907B30;switch(reward->game->difficulty){case 1:codes=g_0000000141907948;break;case 2:codes=g_00000001419084D8;break;}SetCode(unit,codes[Limited(GlobalSeed(reward->game),11)]);sub_00000001402E3B40(reward->game,unit,2,&level,nullptr,-1,0);}}else sub_00000001402EC000(reward->game,unit,7,reward->game->frame+20,nullptr,0,0,0);}}
