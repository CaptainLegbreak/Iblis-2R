#include "D2Assert.h"
struct Unit;struct Path{char pad[0x70];Unit*target;};struct Unit{int type,classId;unsigned id;char padC[0x2C];Path*path;char pad40[0xC];int seq;char pad50[0xD4];unsigned flags;char pad128[4];int context,node;};struct Game{char pad[0x106];unsigned char version;};struct Skill{char pad[0x190];unsigned calc[4];char pad1A0[0xAD];unsigned char hitClass;};
void* GetSkill(unsigned char,int); // 0x000000014006CD90
void Validate(Game*,Unit*); // 0x0000000140378760
inline Path* UnitPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline Unit* PathTarget(Path*p){if(p)return p->target;return nullptr;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);auto target=PathTarget(UnitPath(u));if(target!=u)return target;return nullptr;}

extern "C" void* memcpy(void*,const void*,unsigned long long);
inline int Sequence(const Unit*u){D2_ASSERT(u);int frame;memcpy(&frame,(const char*)u+0x4C,sizeof(frame));return frame>>8;}
// Complete supported349530 actualsequencegetter; typedprefixfield view fromsource provenoffset4C, no probe ofunrelatedcode.
int MeleeRange(Unit*); // 0x0000000140282B00
Unit* NextAura(Game*,Unit*,int,int,int,int,int,void*); // 0x00000001403AE2C0
void SetTarget(Unit*,Unit*); // 0x000000014027EC60
// iblis: differs equivalent known actual unit/targetprefixes, fulltwoformals copiedfrommatched setter.
void Attack(Game*,Unit*,Unit*,void*,int,int,int,unsigned char,bool); // 0x000000014046E940
void Drain(Game*,Unit*,Unit*,int,bool); // 0x000000014039B150
// Modern supported5678B0 proves full9slotsharedattack +full5slotdurability; actual primarySkills4038 melee search isMeleeRange+4.
// 0x000000014046F890
int SKILLS_SrvDo070_DoubleSwing(Game*g,Unit*u,int skill,int level){auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;auto target=Target(g,u);if(Sequence(u)%2){if(u)u->flags|=0x40;const int range=MeleeRange(u)+4;const int id=target?(int)target->id:-1;target=NextAura(g,u,0,0,range,0x100003,id,nullptr);if(!target)return 0;SetTarget(u,target);}else if(!target)return 0;Attack(g,u,target,(void*)row,skill,level,0,row->hitClass?row->hitClass:0x80,false);Drain(g,u,target,0,true);return 1;}
