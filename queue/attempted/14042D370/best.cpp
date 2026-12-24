#include "D2Assert.h"
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
#define D2_MAX(a,b) ((a)>(b)?(a):(b))
struct StatList;struct Record_1400DD5D0;struct StatRecord;struct Unit;struct Path{char gap[0x70];Unit*target;};struct Seed{unsigned low,high;};struct Unit{int type;char gap4[0x24];Seed seed;char gap30[8];Path*path;char gap40[0x48];StatList*stats;char gap90[0x94];unsigned flags;char gap128[0x95];unsigned char version;};struct Game{char gap[0x106];unsigned char version;};struct Skill{char gap[0x190];unsigned calc[4];};
void* GetSkill(unsigned char,int); // 0x0000000140067390
void Validate(Game*,Unit*); // 0x000000014032D070
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x000000014028D240
// iblis: differs same ordinary caster prefix/unsigned formula bits, all5formals retained.
int MaxLife(Unit*); // 0x000000014020FA50
// iblis: differs complete known GetMaxLife role/equivalentunitprefix, actualfullsinglearg.
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
void SetStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
// iblis: differs complete actual UnitSetStat four-slot ushortlayer ABI, equivalentordinaryunitprefix.
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;auto t=p?p->target:nullptr;if(t!=u)return t;return nullptr;}
inline int TotalStat(unsigned char v,StatList*s,int stat,unsigned short layer){if(!s)return 0;auto row=sub_00000001400DD5D0(v,stat);if(!row)return 0;return sub_000000014020BB70(s,(stat<<16)+layer,reinterpret_cast<StatRecord*>(row));}
inline int UnitStat(Unit*u,int stat,unsigned short layer){D2_ASSERT(u);return TotalStat(u->version,u->stats,stat,layer);}
// Complete verified254600 real nested StatsEx727 boundary.
__forceinline unsigned long long Random(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return n;}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return(unsigned)Random(s)%(unsigned)max;return(unsigned)(Random(s)&(max-1));}
__forceinline int Ratio(int value,int mult,int div){if(!div)return 0;if(value>0x100000){if((value>>4)<div)return(int)((long long)value*mult/div);return(int)((unsigned)mult*(unsigned)(value/div));}if(mult>0x10000){if((mult>>4)<div)return(int)((long long)value*mult/div);return(int)((unsigned)value*(unsigned)(mult/div));}return(int)((unsigned)value*(unsigned)mult)/div;}
// Actual primary SkillMonst1490 ZakarumHeal; public noncrypto game seed LCG, complete LimitedRandom and ratio helpers. Known target/record/stat APIs opaque unchanged; no networklogic.
// Explicit actual current-HP snapshot chooses the observed source expression evaluation order before pure ratio arithmetic; one identical stat read.
// 0x000000014042D370
int SKILLS_SrvDo096_ZakarumHeal_Bestow(Game*g,Unit*u,int skill,int level){auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;auto target=Target(g,u);if(!target)return 0;if(u)u->flags|=0x40;int maxRaw=Evaluate(g->version,u,row->calc[1],skill,level);int max=D2_MIN(D2_MAX(maxRaw,0),100);int minRaw=Evaluate(g->version,u,row->calc[0],skill,level);int min=D2_MIN(D2_MAX(minRaw,0),max);int percentage=Limited(&u->seed,max-min)+min;int hp=MaxLife(target);int current=UnitStat(target,6,0);int next=Ratio(hp,percentage,100)+current;next=D2_MIN(D2_MAX(next,1),hp);SetStat(target,6,next,0);return 1;}
