#include "D2Assert.h"
struct Unit;struct Path{char gap[0x70];Unit*target;};struct Skill{char gap[0x24];int count;};struct SkillList{char gap[0x18];Skill*used;};struct Damage{char bytes[0x180];};struct Combat{void*unknown;int aType,aId,dType,dId;Damage damage;Combat*next;};
struct Unit{int type,classId,id,mode;char gap10[0x28];Path*path;char gap40[0xC0];SkillList*skills;Combat*combat;char gap110[0x14];unsigned flags,flagsEx;};struct Game{};
void Validate(Game*,Unit*); // 0x0000000140378760
void Alloc(Game*,Unit*,Unit*,int,int); // 0x000000014044D0B0
void Release(Game*,Unit*,int,Damage*); // 0x000000014044AC50
struct D2GameStrc;
struct D2UnitStrc;
bool Drain(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nFlags, bool bKnockback);   // 0x000000014039B150
// Full supported56FB50/actual SkillAss DragonClaw, ordinary five-slot combat alloc, four-slot progressive release and five-slot durability roles; opaque unchanged.
inline Skill* Used(Unit*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
inline Unit* PathTargetUnit(Path*p){if(!p)return nullptr;return p->target;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto t=PathTargetUnit(u->path);return t!=u?t:nullptr;}
inline Damage* FindDamage(Unit*u,Unit*t){if(!u||!t)return nullptr;for(auto c=u->combat;c;c=c->next){if(c->aType==u->type&&c->aId==u->id&&c->dType==t->type&&c->dId==t->id)return &c->damage;}return nullptr;}
// Complete ordinary SUnitDmg.cpp2588 GetDamageFromUnits body, actual Combat damage18/next198 offsets.
inline bool Dead(Unit*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:if(u->mode==0||u->mode==17)return true;return false;case 1:if(u->mode==0||u->mode==12)return true;return false;}if(u->flagsEx&0x4000000)return true;return false;}
// 0x000000014044D400
int SKILLS_SrvDo046_DragonClaw(Game*g,Unit*u,int skill,int level){auto used=Used(u);auto target=Target(g,u);if(!used||!target)return 0;if(used->count%2==0){Alloc(g,u,target,skill,level);auto d=FindDamage(u,target);if(d)Release(g,u,skill,d);Drain(reinterpret_cast<D2GameStrc*>(g), reinterpret_cast<D2UnitStrc*>(u), reinterpret_cast<D2UnitStrc*>(target), 0, true);if(Dead(u))return 1;if(u)u->flags&=~0x40u;}else{Alloc(g,u,target,skill,level);auto d=FindDamage(u,target);if(d)Release(g,u,skill,d);Drain(reinterpret_cast<D2GameStrc*>(g), reinterpret_cast<D2UnitStrc*>(u), reinterpret_cast<D2UnitStrc*>(target), 0, true);if(Dead(u))return 1;if(u)u->flags|=0x40;}++used->count;return 1;}
