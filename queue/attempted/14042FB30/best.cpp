#include "D2Assert.h"
struct Unit;struct Path{char pad[0x70];Unit*target;};struct Skill{char pad[0x24];int value;char pad28[4];int targetType,targetId;};struct SkillList{char pad[0x18];Skill*used;};
struct Unit{int type,classId,id;char padC[0x2c];Path*path;char pad40[0xc0];SkillList*skills;};struct Game{char pad[0x106];unsigned char version;};struct Record{char pad[0x190];int calc[4];};
void* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
int sub_000000014028D240(unsigned char,Unit*,int,int,int); // 0x000000014028D240
// iblis: differs actual same Unit pointer projection of ordinary formula evaluator canonical Object_1401B5340.
void sub_000000014032D070(Game*,Unit*); // 0x000000014032D070
// iblis: differs complete SUnit.cpp718 real validation game/unit ABI; result ignored.
inline Skill* Used(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
inline Unit* Target(Game*g,Unit*u){sub_000000014032D070(g,u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;return target!=u?target:nullptr;}
struct Seed{unsigned low,high;};
// Actual noncryptographic Init helpers Unknown_00650D70.cpp82; canonical D2MOO D2Seed.h39/49 full64 Roll and unsigned32 limited result, plus actual Items wrapper.
inline void Init(Seed*s){s->low=1;s->high=666;}inline void InitLow(Seed*s,unsigned low){s->low=low;s->high=666;}
inline unsigned long long Roll(Seed*s){unsigned long long value=(unsigned long long)s->low*0x6ac690c5+s->high;s->high=(unsigned)(value>>32);s->low=(unsigned)value;return value;}
inline unsigned SeedLimited(Seed*s,int max){if(max>0){if((max-1)&max)return (unsigned)Roll(s)%max;return Roll(s)&(max-1);}return 0;}
inline unsigned Limited(Seed*s,int max){return SeedLimited(s,max);}
// non-original: commutative seed sum target-first and independent final type-before-id publication; unchanged values/access count.
// Complete primary SkillMonst2241, anchoredStart55, current parameter projections value24/type2C/id30.
// 0x000000014042FB30
int sub_000000014042FB30(Game*g,Unit*u,int skillId,int level){auto row=(Record*)sub_0000000140067390(g->version,skillId);if(!row)return 0;auto skill=Used(u);if(!skill)return 0;auto target=Target(g,u);if(!target)return 0;Seed seed;Init(&seed);InitLow(&seed,(target?target->id:-1)+(u?u->id:-1));int minimum=sub_000000014028D240(g->version,u,row->calc[0],skillId,level);int maximum=sub_000000014028D240(g->version,u,row->calc[1],skillId,level);int value=Limited(&seed,maximum-minimum)+minimum;if(value<1)value=1;skill->value=value;skill->targetType=target?target->type:6;skill->targetId=target->id;return 1;}
