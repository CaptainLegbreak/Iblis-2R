// Source-anchored Horadric chest gameplay; complete modern93847 and primary a2q3.cpp bodies.
#include "D2Assert.h"
struct Game;struct Unit;struct D2ItemDropStrc;
struct ItemData{char u0[0x18];unsigned flags;};
struct Unit{int type;unsigned cls;int id;unsigned mode;ItemData* data;char u18[0x100];unsigned dropCode;};
struct Quest{int id;char u4[0x30];int dropCount;int staffs;char u3C[4];int cubes;char u44[4];unsigned char staffDropped,cubeDropped;char u4A[0x2C6];Quest* prev;};
struct Seed{unsigned low,high;};
struct Control{Quest* last;char u8[0x1C];Seed seed;};
struct Game{char u0[0x21D8];Control* control;};
struct Context{Game* game;Unit* unit;Unit* player;void* seed;int id;};
using Iterate=int(*)(Game*,Unit*,void*);
int sub_000000014036BA20(Context*); // 0x000000014036BA20
void SUNIT_IterateUnitsOfType(Game*,int,void*,Iterate); // 0x0000000140378CE0
Unit* sub_000000014032CE10(Game*,Unit*,int,int*,D2ItemDropStrc*,int,int); // 0x000000014032CE10
// iblis: differs full source proves seven-formal pointer-return DropItemAtUnit; actual Unit/Game prefixes, stock drops legacy constants5/6.
Unit* sub_00000001403EECE0(Context*,int); // 0x00000001403EECE0
// iblis: differs Context is the same source-proven operation record as canonical Op; pointer ABI unchanged.
void sub_00000001403EEA60(Game*,Unit*,unsigned,int); // 0x00000001403EEA60
inline unsigned Mode(Unit*u){if(!u)return 0;return u->mode;}
inline void SetDropCode(Unit*u,unsigned code){D2_ASSERT(u);u->dropCode=code;}
inline Quest* FindQuest(Game*g,int id){auto c=g->control;if(c)for(auto q=c->last;q;q=q->prev)if(q->id==id)return q;return nullptr;}
inline Seed* GetSeed(Game*g){D2_ASSERT(g->control);return &g->control->seed;}
// Ordinary noncryptographic game RNG, actual SEED/Items/Objects helper family.
inline unsigned long long Roll(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
inline unsigned Limited(Seed*s,int max){if(max>0){if((max-1)&max)return (unsigned)Roll(s)%max;return (unsigned)Roll(s)&(max-1);}return 0;}
inline unsigned ItemsLimited(Seed*s,int max){return Limited(s,max);}
inline int ObjectsRange(Seed*s,int min,int max){return ItemsLimited(s,max-min)+min;}
inline void ItemFlag(Unit*u){if(u && u->type==4 && u->data)u->data->flags|=0x10;}
int Callback(Game*,Unit*,void*); // 0x000000014040A490
// 0x000000014040B940
int sub_000000014040B940(Context*op){
 if(Mode(op->unit)!=0)return 0;
 D2_ASSERT(sub_000000014036BA20(op));SetDropCode(op->unit,543585133u);
 auto q=FindQuest(op->game,9);q->dropCount=0;q->staffDropped=1;
 SUNIT_IterateUnitsOfType(op->game,0,op->player,Callback);
 for(int i=0;i<q->dropCount;++i){int level;auto item=sub_000000014032CE10(op->game,op->unit,7,&level,nullptr,-1,1);if(item){ItemFlag(item);++q->staffs;}}
 sub_00000001403EECE0(op,4);
 int count=ObjectsRange(GetSeed(op->game),5,10);
 for(int i=0;i<count;++i)sub_00000001403EEA60(op->game,op->unit,0x20646C67,2);
 return 1;
}
