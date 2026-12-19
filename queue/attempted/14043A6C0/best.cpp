#include "D2Assert.h"
struct Quest;struct Seed{unsigned low,high;};struct Control{Quest*first;char gap8[0x1c];Seed seed;};struct Game{char gap[0x21d8];Control*control;};struct Unit{int type,index,id;unsigned mode;char gap10[0x108];unsigned dropCode;};struct Op{Game*game;Unit*object;Unit*player;};struct Quest{int id;char gap4[0x28];int count,eyes,brains,hearts;char gap3c[8];unsigned char eye,brain,heart;char gap47[0x2c9];Quest*next;};struct ItemDrop;
int Select(Op*); // 0x000000014036BA20
void Gold(Game*,Unit*,unsigned,int); // 0x00000001403EEA60
Unit* DropItem(Game*,Unit*,int,int*,ItemDrop*,int,int); // 0x000000014032CE10
// iblis: differs actual ordinary itempointer return and fullsevenDropItem args as proved exactInifussTree.
Unit* Drop(Op*,int); // 0x00000001403EECE0
using Callback=int(*)(Game*,Unit*,void*);
void SUNIT_IterateUnitsOfType(Game*,int,Unit*,Callback); // 0x0000000140378CE0
inline unsigned Mode(Unit*u){return u?u->mode:0;}
inline Seed* GlobalSeed(Game*g){D2_ASSERT(g->control);return &g->control->seed;}
__forceinline unsigned Random(Seed*s){unsigned long long n=(unsigned long long)s->high+(unsigned long long)s->low*0x6ac690c5;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return (unsigned)n;}
inline Quest* GetQuest(Game*g){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==16)return q;return nullptr;}
inline void SetCode(Unit*u,unsigned code){D2_ASSERT(u);u->dropCode=code;}
int CountDrop(Game*,Unit*,void*); // 0x000000014043A180
// Complete primarya3q2 callback/chest59 +supported1405EAD60, actualembedded questdata. Labelled64-bit boundedgold-loop counter preserves mathematicallybounded5..9 iteration values.
// 0x000000014043A6C0
int OBJECTS_OperateFunction59_KhalimChest(Op*o,int operate){if(Mode(o->object))return 0;D2_ASSERT(Select(o));const int n=Random(GlobalSeed(o->game))%5+5;for(unsigned long long i=(unsigned)n;i>0;--i)Gold(o->game,o->object,0x20646c67,2);SetCode(o->object,544367217);auto q=GetQuest(o->game);q->count=0;SUNIT_IterateUnitsOfType(o->game,0,o->player,CountDrop);for(int i=0;i<q->count;++i){int level;if(DropItem(o->game,o->object,2,&level,nullptr,-1,1)){++q->brains;q->brain=1;}}Drop(o,4);D2_ASSERT(Mode(o->object)!=0);return 1;}

// Labelled non-original bounded count-down: unsigned modulo5+5 is proven5..9, so unsigned64 counter preserves all iterations without signed extension.
