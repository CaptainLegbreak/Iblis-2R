// iblis: std:c++17
// Full primary CommonSkills2791 RefreshSkill; modern fourteen passive stats, packed layer and force flag locally adapted.
#include "D2Assert.h"
using U64=unsigned long long;
struct Row{short id;char gap2[0xB2];short state,layer;unsigned char kind;char gapb9;short stats[14];char gapd6[2];int calc[14];};
struct Skill{Row*record;Skill*next;char gap10[0x28];int level;char gap3c[8];int owner;char gap48[4];int flags;};
struct Skills{Skill*first;};
struct Unit{char gap0[0x100];Skills*skills;char gap108[0xB5];unsigned char version;};
struct List{char gap0[0x1C];int state;};
struct StatRecord;
struct Tables{char gap0[0x2D0];int stateCount;char gap2d4[0x1298-0x2D4];int statCount;char gap129c[0x1500-0x129C];int*maxLevel;};
struct Slot{Tables*table;void*unused;};
extern Slot g_0000000141D259C0[]; // 0x141D259C0
Row* sub_0000000140067390(unsigned char,int); // 0x140067390
List* sub_000000014020EC20(Unit*,int); // 0x14020EC20
void sub_000000014020D2B0(unsigned char,List*); // 0x14020D2B0
void sub_000000014020D610(unsigned char,List*); // 0x14020D610
int sub_000000014024B130(Unit*,Skill*,int); // 0x14024B130
List* sub_0000000140246BE0(Unit*,int,int); // 0x140246BE0
StatRecord* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int sub_000000014020BB00(List*,int,StatRecord*); // 0x14020BB00
int sub_000000014028D240(unsigned char,Unit*,int,int,int); // 0x14028D240
void STATLIST_SetStatValue(unsigned char,List*,int,int,unsigned short); // 0x14020E3E0
void sub_0000000140255720(Unit*,int); // 0x140255720
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Slot* TableSlot(unsigned char v){D2_ASSERT(v>=1&&v<=3);return &g_0000000141D259C0[v];}
inline Skill* Highest(Unit*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;auto s=u->skills->first;if(!s)return nullptr;Skill*best=nullptr;do{if(s->record->id==id&&!s->flags){if(!best)best=s;else if(s->owner==-1)best=s;else if(best->owner!=-1&&s->level>best->level)best=s;}s=s->next;}while(s);return best;}
inline int SkillLevel(Unit*u,Skill*s){int n=s->level;if(s->owner==-1)n+=sub_000000014024B130(u,s,0);auto t=TableSlot(u->version)->table;if(n<0)n=0;if(n>=*t->maxLevel)n=*t->maxLevel;return n;}
inline int Value(unsigned char v,List*l,int stat){auto r=sub_00000001400DD5D0(v,stat);if(!r)return 0;return sub_000000014020BB00(l,stat<<16,r);}
// 0x140248460
void SKILLS_RefreshSkill(Unit*u,int id,unsigned char force){unsigned char version=Version(u);auto row=sub_0000000140067390(version,id);if(!row)return;short state=row->state;if(state<=0)return;auto slot=TableSlot(version);if(state>=slot->table->stateCount)return;auto skill=Highest(u,id);if(!skill){auto old=sub_000000014020EC20(u,state);if(old){sub_000000014020D2B0(u->version,old);if(old->state>=0)sub_000000014020D610(u->version,old);}return;}int level=SkillLevel(u,skill);auto list=sub_0000000140246BE0(u,row->state,level);if(!list)return;if(!force&&Value(version,list,351)==level)return;for(int i=0;i<14;++i){if(row->stats[i]<0||row->stats[i]>=slot->table->statCount)break;int value=sub_000000014028D240(version,u,row->calc[i],id,level);unsigned short layer=row->layer>0?row->layer:0;layer|=(unsigned short)(row->kind<<14);STATLIST_SetStatValue(version,list,row->stats[i],value,layer?layer:0);}STATLIST_SetStatValue(version,list,350,id,0);STATLIST_SetStatValue(version,list,351,level,0);sub_0000000140255720(u,row->state);}
