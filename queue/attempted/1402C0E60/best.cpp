#include "D2Assert.h"
// Complete primarySkills2729 callback3, anchored by validated first7 formula table163D690 and independent controls.
struct Record{short id;};struct Skill{Record*record;Skill*next;char u10[0x28];int level;char u3c[8];int owner;char u48[4];int exclude;};struct List{Skill*first;};struct Unit{char u0[0x100];List*skills;char u108[0xb5];unsigned char version;};struct Context{char u0[0x18];Unit*owner;};struct Tables{char u0[0x1500];int*maxLevel;};struct Slot{Tables*t;void*unused;};
extern Slot g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual16B bank slot and source-known MaxLevel pointer1500 prefix.
int GetBonus(Unit*,Skill*,int); // 0x140292180
// Actual ordinary GetBonusSkillLevel currentthreeformals; real third0 retained, no callee body/clobber reconstruction.
int Special(unsigned char,Unit*,unsigned char,int,int); // 0x14028DCD0
// iblis: differs actualsame Unit identity as void* canonical source, real byte parameter and allfiveinputs retained.
inline Skill* Highest(Unit*u,int id){if(!u->skills)return nullptr;auto skill=u->skills->first;Skill*highest=nullptr;for(;skill;skill=skill->next){if(skill->record->id==id&&!skill->exclude&&(!highest||skill->owner==-1||(highest->owner!=-1&&skill->level>highest->level)))highest=skill;}return highest;}
__forceinline int MaxLevel(Unit*u){unsigned char version=u->version;D2_ASSERT(version>=1&&version<=3);return *g_aDataTables[version].t->maxLevel;}
#define D2_MAX(a,b) ((a)>(b)?(a):(b))
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
inline int Level(Unit*u,Skill*s,int bonus){if(u&&s){int level=s->level;if(bonus&&s->owner==-1)level+=GetBonus(u,s,0);level=D2_MAX(level,0);return D2_MIN(level,MaxLevel(u));}return 0;}
// Non-original stable owner snapshot of immutable formula context; actual bonus helper reads unit/skill, not this local callback context.
// Actual modernleadingdataset plus fullclassic skill/param/unused/context inputs; source known thirdformulaunused retained.
// 0x00000001402C0E60
int SKILLS_CalcOtherSkillParamCallback(unsigned char version,int skillId,int param,int unused,Context*context){if(!context)return 0;Unit*owner=context->owner;int level=0;if(owner){auto skill=Highest(owner,skillId);if(skill)level=Level(owner,skill,1);}return Special(version,owner,(unsigned char)param,skillId,level);}
