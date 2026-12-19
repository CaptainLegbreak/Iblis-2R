#include "D2Assert.h"
struct Unit;struct Path{char gap[0x70];Unit*target;};
struct Stats{char gap[0x1c];int flags;char rest[0xb1c];unsigned bits[1];};
struct Unit{int type,id;char gap8[0x20];unsigned seed,high;char gap30[8];Path*path;char gap40[0x48];Stats*stats;char gap90[0x98];unsigned flagsEx;char gap12c[0x91];unsigned char version;};
struct Game{char gap[0x106];unsigned char version;};struct Skill{char gap[0x190];unsigned calc[4];};struct Monster{char gap[5];unsigned char flags;};struct State{char gap[0x12];unsigned char flags;};
struct Tables{char gap[0x2d0];int count;};struct Slot{Tables*t;void*unused;};
extern Slot data[4]; // 0x0000000141E14C40
// iblis: differs canonical sixteen-byte slots with actual DWORD state count2D0.
void* GetSkill(unsigned char,int); // 0x000000014006CD90
Monster* Mon(unsigned char,int); // 0x000000014006CB50
// iblis: differs source-known ordinary monster-record prefix atflagbyte5.
State* StateRecord(unsigned char,int); // 0x00000001401B75D0
// iblis: differs same44-byte state record prefix, disguise flagbyte12.
int Usable(Unit*,int); // 0x0000000140294290
void Refresh(Unit*); // 0x00000001402AA2B0
void Validate(Game*,Unit*); // 0x0000000140378760
// iblis: differs full ordinary target validation preserves actual game/unit formals.
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs equivalent ordinary unitpointer and unsigned formula bits, allfive formals.
int Potion(Game*,Unit*,int); // 0x000000014046EFE0
Unit* Drop(Game*,Unit*,unsigned); // 0x00000001403B50A0
// Current ordinary drop helper fixed normal quality internally; three observed ABI formals.
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return data[v].t->count;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;return p->target!=u?p->target:nullptr;}
// Labelled non-original Win64 identity view of actual pointer equality, no tagged bits.
inline int Check(Unit*u){if(!u)return 0;switch(u->type){case 0:case 1:case 3:if(118<Count(u->version)){auto s=u->stats;if(!s||s->flags>=0)return 0;return s->bits[0]&(1u<<22);}break;}return 0;}
inline void Toggle(Unit*u){if(118<Count(u->version)){if(u){auto s=u->stats;if(s&&s->flags<0){auto old=s->bits[0]&(1u<<22);s->bits[0]|=1u<<22;if(!old){s->bits[(Count(u->version)+31)/32]|=1u<<22;auto r=StateRecord(u->version,118);if(r&&(r->flags&2))u->flagsEx|=8;}}}Refresh(u);}}
inline int Selectable(Unit*u){if(!u||!Usable(u,0))return 0;if(u->type!=1)return 0;auto r=Mon(u->version,u->id);if(!r)return 0;return (r->flags&16)!=0;}
// Full primary SkillBar287 and StatsEx check; preserve actual integer-result lifetime across generic state helper.
// 0x000000014046EE70
int SKILLS_SrvSt33_FindPotion_GrimWard(Game*g,Unit*u,int skill,int level){auto t=Target(g,u);if(!t)return 0;int result=Selectable(t);if(!result||!Check(t))return result;return 0;}
