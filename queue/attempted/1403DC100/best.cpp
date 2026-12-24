#include "D2Assert.h"
using Size=unsigned long long;
struct Game{char before[0x106];unsigned char version;char gap[0x16C-0x107];unsigned contextCounter;};
struct Unit;struct Ai{char before[0x60];Game*game;int guid,type;};struct Monster{char before[0x38];Ai*ai;};
struct Record{short id;};struct Skill{Record*record;Skill*next;char gap10[0x28];int level;char gap3c[8];int owner;char gap48[4];int exclude;};struct List{Skill*first;};
struct Unit{int type;char gap4[0xC];Monster*monster;char gap18[0xE8];List*skills;char gap108[0x1BD-0x108];unsigned char version;};
Unit*sub_000000014032BC80(Game*,int,int); // 0x000000014032BC80
int sub_000000014024B130(Unit*,Skill*,int); // 0x000000014024B130
// iblis: differs complete primary Skills GetSkillLevel bonus role uses actual Unit/Skill objects, three slots retained; older weak Game/Entry names do not change physical pointer ABI. No body/clobber claim.
int sub_000000014023A4B0(Unit*); // 0x000000014023A4B0
void sub_0000000140368B50(Game*,Unit*,Unit*,int,int,int,int,int); // 0x0000000140368B50
struct Tables{char before[0x1158];void*missiles;Size count;char gap[0x1500-0x1168];int*maxLevel;};
struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
inline Unit*Owner(Unit*u){if(!u||u->type!=1)return nullptr;auto a=u->monster?u->monster->ai:nullptr;if(!a||!a->game)return nullptr;return sub_000000014032BC80(a->game,a->type,a->guid);}
inline Skill*Highest(Unit*u,int id){if(!u->skills)return nullptr;auto skill=u->skills->first;Skill*highest=nullptr;for(;skill;skill=skill->next)if(skill->record->id==id&&!skill->exclude&&(!highest||skill->owner==-1||(highest->owner!=-1&&skill->level>highest->level)))highest=skill;return highest;}
inline int SkillLevel(Unit*u,Skill*s){int level=s->level;if(s->owner==-1)level+=sub_000000014024B130(u,s,0);auto tables=GetTables(u->version);level=level>0?level:0;return level<*tables->maxLevel?level:*tables->maxLevel;}
inline unsigned NextContext(Game*g){if(!g)return~0u;unsigned old=g->contextCounter;unsigned next=old==0x7ffffffeu?1:old+1;g->contextCounter=next;return next;}
inline int Velocity(unsigned char v){auto t=GetTables(v);if(t->count<=90)return 0;return ((unsigned char*)t->missiles)[90*460+0xC0];}
inline const int& Max(const int&a,const int&b){return a<b?b:a;}
inline const int& Min(const int&a,const int&b){return a<b?a:b;}
// Complete primary MonsterUnique1818 +validated UMOD42/2; known source AiGeneral509/Skills helpers.
// 0x00000001403DC100
void sub_00000001403DC100(Game*g,Unit*u,int mod,int unique){if(!unique)return;int level=1;auto owner=Owner(u);if(owner){auto skill=Highest(owner,268);if(skill)level=SkillLevel(owner,skill)/2+1;}level=Min(Max(level,1),15);if(sub_000000014023A4B0(u)>10)level=1;unsigned context=NextContext(g);int velocity=Velocity(g->version);sub_0000000140368B50(g,u,u,90,0,level,context,velocity);}
