#include "D2Assert.h"
struct Unit;struct StatList;struct Path{char pad[0x70];Unit*target;};struct Unit{int type;char pad4[0x34];Path*path;char pad40[0xE4];unsigned flags;};struct Game{char pad[0x106];unsigned char version;};
void* GetSkill(unsigned char,int); // 0x000000014006CD90
void Validate(Game*,Unit*); // 0x0000000140378760
int CanImpregnate(Unit*,Unit*); // 0x0000000140464220
// Complete primarySkillDruid902/CanImpregnate +supported586D20 confirms this ordinary target-validation role/fulltwoformals; body remainsopaque.
using RemoveFn=void(*)(Unit*,int,StatList*);
void RemovePregnant(Unit*,int,StatList*); // 0x00000001404643A0
struct Params{Unit*caster;Unit*target;int skill,level,duration,expire,flags,state;RemoveFn callback;Params():duration(0),flags(0){} };
void* Apply(Params*); // 0x00000001403AEF40
// Actual48B source stateeffect parameterrecord, modern expire1C=-1/state24=110/callback28, complete current singlepointer API unchanged.
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto target=path->target;if(target!=u)return target;return nullptr;}
// Complete actual primarySkillAss.cpp433/005D2250 +fullsupported586D20; currentreal CanImpregnate stayscall, no unknown/protectedbody. Source targetgetter retailasserts retained.
// Non-original partialzero constructor boundary: only actual duration/flags zero fields needinitialization beforethe same complete explicit assignments; no uninitialized field reachesApply.
// 0x0000000140464500
int SKILLS_SrvDo133_Impregnate(Game*g,Unit*u,int skill,int level){if(!GetSkill(g->version,skill))return 0;if(u)u->flags|=0x40;auto target=Target(g,u);if(!target)return 0;if(!CanImpregnate(u,target))return 0;Params params;params.caster=u;params.target=target;params.skill=skill;params.level=level;params.expire=-1;params.state=110;params.callback=RemovePregnant;Apply(&params);return 1;}
