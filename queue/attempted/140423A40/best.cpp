#include "D2Assert.h"
extern "C" int memcmp(const void*,const void*,unsigned long long);
struct Unit;struct Path{char gap[0x70];Unit*target;};
struct Stats{char gap[0x1c];int flags;char rest[0xb1c];unsigned bits[1];};
struct Unit{int type,id;char gap8[0x20];unsigned seed,high;char gap30[8];Path*path;char gap40[0x48];Stats*stats;char gap90[0x98];unsigned flagsEx;char gap12c[0x91];unsigned char version;};
struct Game{char gap[0x106];unsigned char version;};struct Skill{char gap[0x190];unsigned calc[4];};struct Monster{char gap[5];unsigned char flags;};struct State{char gap[0x12];unsigned char flags;};
struct Tables{char gap[0x2d0];int count;};struct Slot{Tables*t;void*unused;};
extern Slot data[4]; // 0x0000000141D259C0
// iblis: differs canonical sixteen-byte slots with actual DWORD state count2D0.
void* GetSkill(unsigned char,int); // 0x0000000140067390
Monster* Mon(unsigned char,int); // 0x0000000140067150
// iblis: differs source-known ordinary monster-record prefix atflagbyte5.
State* StateRecord(unsigned char,int); // 0x0000000140180910
// iblis: differs same44-byte state record prefix, disguise flagbyte12.
int Usable(Unit*,int); // 0x000000014024D2D0
void Refresh(Unit*); // 0x0000000140262540
void Validate(Game*,Unit*); // 0x000000014032D070
// iblis: differs full ordinary target validation preserves actual game/unit formals.
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x000000014028D240
// iblis: differs equivalent ordinary unitpointer and unsigned formula bits, allfive formals.
int Potion(Game*,Unit*,int); // 0x0000000140423860
Unit* Drop(Game*,Unit*,unsigned); // 0x0000000140369370
// Current ordinary drop helper fixed normal quality internally; three observed ABI formals.
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return data[v].t->count;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;return p->target!=u?p->target:nullptr;}
// Labelled non-original Win64 identity view of actual pointer equality, no tagged bits.
inline bool Check(Unit*u){if(!u)return false;switch(u->type){case 0:case 1:case 3:if(118<Count(u->version)){auto s=u->stats;return s&&s->flags<0&&(s->bits[0]&(1u<<22));}break;}return false;}
inline void Toggle(Unit*u){if(118<Count(u->version)){if(u){auto s=u->stats;if(s&&s->flags<0){auto old=s->bits[0]&(1u<<22);s->bits[0]|=1u<<22;if(!old){s->bits[(Count(u->version)+31)/32]|=1u<<22;auto r=StateRecord(u->version,118);if(r&&(r->flags&2))u->flagsEx|=8;}}}Refresh(u);}}
// Full primary SkillBar360, Items7289 and StatsEx1177/1221, ordinary in-process room refresh remains opaque.
// 0x0000000140423A40
int SKILLS_SrvDo069_FindPotion(Game*g,Unit*u,int skill,int level){auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;auto t=Target(g,u);if(!t||!Usable(t,0))return 0;const int type=t->type,one=1;if(memcmp(&type,&one,4))return 0;auto mon=Mon(t->version,t->id);if(!mon||!(mon->flags&16))return 0;if(Check(t))return 0;Toggle(t);Refresh(t);const int chance=Evaluate(g->version,u,row->calc[0],skill,level);unsigned long long n=0x6ac690c5ull*u->seed+u->high;u->seed=(unsigned)n;u->high=(unsigned)(n>>32);if((int)((unsigned)n%100)<chance){const unsigned code=Potion(g,u,skill);Drop(g,t,code);}return 1;}

// Labelled non-original DWORD representation equality retains the actual generic state wrapper instead of optimizing it on the previously-tested monster type.
