#include "D2Assert.h"
struct Record_1401B7560{short id;char gap2[0x24];unsigned char flags26;char gap27[0x25D];unsigned char element;};
struct Record_14006E6C0{char gap0[2];signed char page;};
struct Skill{Record_1401B7560*record;Skill*next;char gap10[0x28];int level,bonus;char gap40[4];int owner;};struct SkillList{Skill*first;};
struct Unit{char gap0[0x100];SkillList*skills;char gap108[0xB5];unsigned char version;};
struct Tables{char gap0[0x1500];int*maxLevel;};struct Slot{Tables*t;void*other;};
extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B dataset slots and max-level table1500.
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs compatible consumed Skills record fields.
Record_14006E6C0*sub_000000014006E6C0(unsigned char,int); // 0x14006E6C0
// iblis: differs compatible consumed SkillDesc page field.
int sub_000000014024B130(Unit*,Skill*,int); // 0x14024B130
Skill*sub_0000000140248D50(Unit*,int); // 0x140248D50
void sub_0000000140248F70(Unit*,int,int,int); // 0x140248F70
void sub_0000000140248B10(Unit*,int,int); // 0x140248B10
void sub_00000001402487B0(Unit*,int); // 0x1402487B0
// iblis: differs equivalent Unit identity, actual integer-zero refresh flag.
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
// Labelled reference view of the actual immutable maximum-level entry.
__forceinline const int& MaximumLevel(unsigned char v){return *GetTables(v)->maxLevel;}
#define ACTUAL_MAX(a,b) ((a)>(b)?(a):(b))
#define ACTUAL_MIN(a,b) ((a)<(b)?(a):(b))
__forceinline int Level(Unit*u,Skill*s,int bonus){if(u&&s){int level=s->level;if(bonus&&s->owner==-1)level+=sub_000000014024B130(u,s,0);level=ACTUAL_MAX(level,0);return ACTUAL_MIN(level,MaximumLevel(u->version));}return 0;}
__forceinline Skill*Find(Unit*u,int id){Skill*s;if(u->skills){for(s=u->skills->first;s;s=s->next)if(s->record->id==id&&s->owner==-1)goto found;}s=nullptr;found:return s;}
__forceinline void AddBonus(Unit*u,int id,int bonus){auto s=Find(u,id);if(!s){if(bonus<=0)return;s=sub_0000000140248D50(u,id);if(!s)return;sub_0000000140248F70(u,id,0,0);}if(s->owner==-1){s->bonus+=bonus;if(s->bonus<0)s->bonus=0;}}
__forceinline bool Enhance(unsigned char v,int id){auto r=sub_0000000140067390(v,id);if(!r)return false;return r->flags26&2;}
// Complete primary Client Skills2305 and modern supported unpaired216070;
// __forceinline Common Skills11031 source; modern AssignSkill(0,0) resets newly-added skill.
// 0x140185280
void sub_0000000140185280(Unit*u,int amount,int element,unsigned char page){
 D2_ASSERT(u);D2_ASSERT(amount);D2_ASSERT(u->skills);
 auto s=u->skills->first;unsigned char v=u->version;
 while(s){auto next=s->next;int id=s->record->id;
  auto record=sub_0000000140067390(v,id);if(!record)continue;
  auto desc=sub_000000014006E6C0(v,id);if(!desc)continue;
  if(Level(u,s,1)>0&&Enhance(v,id)&&(!element||record->element==element)&&(page==4||desc->page==page+1)&&s->owner==-1){
   AddBonus(u,id,amount);auto own=Find(u,id);if(own&&!Level(u,own,1))sub_0000000140248B10(u,id,1);
  }
  s=next;
 }
 sub_00000001402487B0(u,0);
}



