#include "D2Assert.h"
// Full SkilPal.cpp460..559. Modern local cached-stat/deadline block explicitly adapted from owned target.
struct Unit;struct StatList;struct StatRecord{char p0[4];unsigned flags;char p8[0x26];unsigned short maxStat;};
using RemoveCallback=void(*)(unsigned char,Unit*,int,StatList*);
struct StatList{char p0[0xc];int ownerId;char p10[0xc];int flags;char p20[0x28];int cached[6];unsigned deadline;};
struct Game{char p0[0x104];unsigned char difficulty,p105,version;char p107[0x69];unsigned frame;};
struct Unit{int type,cls,id,mode;char p10[0x78];StatList*stats;char p90[0x48];Game*game;char pE0[0xdd];unsigned char version;};
struct Args{int state,skill,level,modifier,duration;int stats[6];char opaque2C[0x20];int values[6];char opaque64[0x20];int affected;StatList*list;int passive;RemoveCallback remove;};
static_assert(__builtin_offsetof(Args,remove)==0x98,"observed callback");
struct Aura{Game*game;Unit*owner;int counter;Args*args;};
struct Curse{Unit*unit,*target;int skill,level,duration,stat,value,state;RemoveCallback callback;};
struct Tables{char p0[0x1298];unsigned long long statCount;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
StatList*Apply(Curse*); // 0x0000000140363230
void DefaultCallback(unsigned char,Unit*,int,StatList*); // 0x0000000140432770
StatRecord*FindRecord(unsigned char,int); // 0x00000001400DD5D0
int Base(StatList*,int,StatRecord*); // 0x000000014020BB00
int Shorten(Game*,Unit*,int); // 0x0000000140432830
struct Unit_14040F240{Unit*unit;Unit_14040F240(Unit*u):unit(u){}};
struct Stat_14040F240{int stat;Stat_14040F240(int n):stat(n){}};
int Penalty(void*,Unit_14040F240,Stat_14040F240,int); // 0x000000014040F240
struct MonRow{char p0[0x1ba];signed char cold[3];};
MonRow*MonRecord(unsigned char,int); // 0x00000001400670E0
void GfxState(Unit*,int); // 0x0000000140255720
int SetList(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
int GetStat(Unit*,int,unsigned short); // 0x000000014020E750
void SetUnit(Unit*,int,int,unsigned short); // 0x000000014020E5D0
void Update(Unit*,const char*,int); // 0x0000000140238EB0
StatList*FindState(Unit*,int); // 0x000000014020EC20
void Expire(unsigned char,void*); // 0x000000014020D2B0
void FreeList(unsigned char,StatList*); // 0x000000014020D610
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
__forceinline int ListStat(Game*g,StatList*s,int id){auto r=FindRecord(g->version,id);if(!r)return 0;return Base(s,id<<16,r);}
__forceinline int Cold(Unit*u,int fallback){auto g=u->game;if(u->type==1){auto r=MonRecord(g->version,u->cls);if(r)return r->cold[g->difficulty];}return fallback;}
__forceinline int OwnerId(Unit*u){if(!u)return-1;return u->id;}
// 0x0000000140432A30
int SKILLS_AuraCallback_BasicAura(Aura*a,Unit*u){Args*p=a->args;Curse curse={};curse.target=u;curse.unit=a->owner;curse.skill=p->skill;curse.level=p->level;curse.duration=p->duration;curse.stat=-1;curse.state=p->state;if(p->remove)curse.callback=p->remove;else if(a->owner==u)curse.callback=DefaultCallback;StatList*list=Apply(&curse);if(!list)return 0;p->list=list;int mod=ListStat(a->game,list,202);p->modifier=mod?mod:p->modifier;D2_ASSERT(u);unsigned frame=u->game->frame;
// Modern ownership handover cache and deadline; six actual used fields, no invented larger arrays.
if(list->ownerId!=OwnerId(a->owner)){list->deadline=frame+p->duration;for(int i=0;i<6;++i){int stat=p->stats[i];if(p->values[i]&&stat>0&&stat<(int)GetTables(a->game->version)->statCount)list->cached[i]=stat;}}
if(list->deadline&&list->deadline<=frame){for(int i=0;i<6;++i){int stat=list->cached[i];if(stat<=0||stat>=(int)GetTables(a->game->version)->statCount)continue;int value=0;auto record=FindRecord(a->game->version,stat);if(record&&!(record->flags&8)){if(ListStat(a->game,list,stat))GfxState(u,curse.state);if(stat==67||stat==68){int cold=Cold(u,0);if(cold>value)value=cold;}SetList(a->game->version,list,stat,value,0);if(stat==68)SetList(a->game->version,list,69,value,0);}else{int old=GetStat(u,stat,0);int next=old;int maxStat=record->maxStat;if(maxStat<(int)GetTables(a->game->version)->statCount){int max=GetStat(u,maxStat,0);if(next>=max)next=max;if(next!=old)SetUnit(u,stat,next,0);}}}list->deadline=0;for(int i=0;i<6;++i)list->cached[i]=0;}
int*statCursor=p->stats;int*valueCursor=p->values;for(int i=0;i<6;++i,++statCursor,++valueCursor){if(!*valueCursor)continue;int stat=*statCursor;if(stat<=0||stat>=(int)GetTables(a->game->version)->statCount)continue;if(stat==110){if(Shorten(a->game,u,*valueCursor))++p->affected;continue;}int value=Penalty(a->game,u,stat,*valueCursor);if(!value)continue;auto record=FindRecord(a->game->version,stat);if(!record)continue;if(!(record->flags&8)){if(ListStat(a->game,list,stat)!=value)GfxState(u,curse.state);if(stat==67||stat==68){int cold=Cold(u,-50);if(value<cold)value=cold;}SetList(a->game->version,list,stat,value,0);if(stat==68)SetList(a->game->version,list,69,value,0);++p->affected;}else{int old=GetStat(u,stat,0);value+=old;int maxStat=record->maxStat;if(maxStat<(int)GetTables(a->game->version)->statCount){int max=GetStat(u,maxStat,0);if(value>=max)value=max;}if(value!=old){SetUnit(u,stat,value,0);++p->affected;}}}
Update(u,".\\SKILLS\\SkilPal.cpp",0);SetList(a->game->version,list,350,p->skill,0);SetList(a->game->version,list,351,p->level,0);SetList(a->game->version,list,202,p->modifier,0);if(p->passive>0&&a->owner==u){auto passive=FindState(u,p->passive);if(passive){Expire(u->version,passive);if(passive->flags>=0)FreeList(a->game->version,passive);GfxState(u,p->passive);}}return 1;}
