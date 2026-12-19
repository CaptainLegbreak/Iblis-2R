#include "D2Assert.h"
struct Record_1401B7560{short id;char gap2[0x24];unsigned char flags26;char gap27[0x25D];unsigned char element;};
struct Record_140078600{char gap0[2];signed char page;};
struct Skill{Record_1401B7560*record;Skill*next;char gap10[0x28];int level,bonus;char gap40[4];int owner;};struct SkillList{Skill*first;};
struct Unit{char gap0[0x100];SkillList*skills;char gap108[0xB5];unsigned char version;};
struct Tables{char gap0[0x1500];int*maxLevel;};struct Slot{Tables*t;void*other;};
extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B dataset slots and max-level table1500.
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs compatible consumed Skills record fields.
Record_140078600*sub_0000000140078600(unsigned char,int); // 0x140078600
// iblis: differs compatible consumed SkillDesc page field.
int sub_0000000140292180(Unit*,Skill*,int); // 0x140292180
Skill*sub_000000014028FD60(Unit*,int); // 0x14028FD60
void sub_000000014028FEF0(Unit*,int,int,int); // 0x14028FEF0
void sub_000000014028FB20(Unit*,int,int); // 0x14028FB20
void sub_000000014028F7C0(Unit*,int); // 0x14028F7C0
// iblis: differs equivalent Unit identity, actual integer-zero refresh flag.
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
// Labelled reference view of the actual immutable maximum-level entry.
__forceinline const int& MaximumLevel(unsigned char v){return *GetTables(v)->maxLevel;}
#define ACTUAL_MAX(a,b) ((a)>(b)?(a):(b))
#define ACTUAL_MIN(a,b) ((a)<(b)?(a):(b))
__forceinline int Level(Unit*u,Skill*s,int bonus){if(u&&s){int level=s->level;if(bonus&&s->owner==-1)level+=sub_0000000140292180(u,s,0);level=ACTUAL_MAX(level,0);return ACTUAL_MIN(level,MaximumLevel(u->version));}return 0;}
__forceinline Skill*Find(Unit*u,int id){Skill*s;if(u->skills){for(s=u->skills->first;s;s=s->next)if(s->record->id==id&&s->owner==-1)goto found;}s=nullptr;found:return s;}
__forceinline void AddBonus(Unit*u,int id,int bonus){auto s=Find(u,id);if(!s){if(bonus<=0)return;s=sub_000000014028FD60(u,id);if(!s)return;sub_000000014028FEF0(u,id,0,0);}if(s->owner==-1){s->bonus+=bonus;if(s->bonus<0)s->bonus=0;}}
__forceinline bool Enhance(unsigned char v,int id){auto r=sub_000000014006CD90(v,id);if(!r)return false;return r->flags26&2;}
// Complete primary Client Skills2305 and modern supported unpaired216070;
// __forceinline Common Skills11031 source; modern AssignSkill(0,0) resets newly-added skill.
// 0x1401BC6D0
void sub_00000001401BC6D0(Unit*u,int amount,int element,unsigned char page){
 D2_ASSERT(u);D2_ASSERT(amount);D2_ASSERT(u->skills);
 auto s=u->skills->first;unsigned char v=u->version;
 while(s){auto next=s->next;int id=s->record->id;
  auto record=sub_000000014006CD90(v,id);if(!record)continue;
  auto desc=sub_0000000140078600(v,id);if(!desc)continue;
  if(Level(u,s,1)>0&&Enhance(v,id)&&(!element||record->element==element)&&(page==4||desc->page==page+1)&&s->owner==-1){
   AddBonus(u,id,amount);auto own=Find(u,id);if(own&&!Level(u,own,1))sub_000000014028FB20(u,id,1);
  }
  s=next;
 }
 sub_000000014028F7C0(u,0);
}



