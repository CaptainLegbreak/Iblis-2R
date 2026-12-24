// Ordinary quest-object init from anchored OBJECT_INIT table and complete primary sources.
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int type;unsigned cls;int id;unsigned mode;char u10[0x114];unsigned flags;};
struct Game;struct Seed{unsigned low,high;};
struct Quest{int id;int unknown4;Game*game;unsigned char p10,notIntro,active,lastState,state;char u15[7];unsigned char status;char u1D[3];char ex[0x2F0];Quest*prev;};
struct Control{Quest*last;char u8[0x1C];Seed seed;};
struct Game{char u0[0x106];unsigned char version;char u107[0x20D1];Control*control;};
struct Init{Game*game;D2UnitStrc*object;D2ActiveRoomStrc*room;Seed*seed;char u20[8];int x,y;};
using Iterate=int(*)(Game*,D2UnitStrc*,void*);
void SUNIT_IterateUnitsOfType(Game*,int,void*,Iterate); // 0x000000014032D5F0
inline Quest* FindQuest(Game*g,int id){auto c=g->control;if(c)for(auto q=c->last;q;q=q->prev)if(q->id==id)return q;return nullptr;}
struct ZooQuest{int id;int unknown4;Game*game;char u10[0xB8];unsigned char initialized;char uC9[3];int monster;};
struct Tables{char u0[0xF98];int monsterCount;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
struct Record_1400670E0{char data[0x1FC];};
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
int ZooNotify(Game*,D2UnitStrc*,void*); // 0x0000000140345970
inline Tables* DataTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline Seed* GetSeed(Game*g){D2_ASSERT(g->control);return &g->control->seed;}
inline unsigned long long Roll(Seed*s){auto n=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return n;}
inline unsigned Limited(Seed*s,int max){if(max>0){if((max-1)&max)return (unsigned)Roll(s)%max;return (unsigned)Roll(s)&(max-1);}return 0;}
inline unsigned ItemsLimited(Seed*s,int max){return Limited(s,max);}
// Non-original explicit retail range boundary: guard max against min before subtracting, then publish signed16 current return.
inline short ObjectsRange(Seed*s,int min,int max){if(max<=min)return (short)min;int value=ItemsLimited(s,max-min)+min;return (short)value;}
// Ordinary noncryptographic game RNG. Retail explicitly sign-extends low16 of chosen ID before DWORD store/query; retain current behavior (classic source used int directly).
// 0x0000000140346380
void sub_0000000140346380(Init*op){auto q=(ZooQuest*)FindQuest(op->game,36);if(q->initialized)return;
 int i=0;int count=DataTables(op->game->version)->monsterCount;
 while(!q->initialized){if(i>=10)break;q->monster=ObjectsRange(GetSeed(q->game),1,count);++i;
 auto r=sub_00000001400670E0(op->game->version,q->monster);int zoo=0;if(r)zoo=(unsigned char)r->data[0x3E]&0x40;if(zoo)q->initialized=1;
 }
 if(!q->initialized){q->initialized=1;q->monster=0;}
 if(q->initialized)SUNIT_IterateUnitsOfType(op->game,0,nullptr,ZooNotify);
}
