#include "D2Assert.h"
struct SkillRow{short id;};struct Skill{SkillRow*row;Skill*next;int state;unsigned flags;char a18[0x14];int x,y;char a2C[0xC];int level;char a3C[8];int owner;char a48[4];int excluded;};struct Skills{Skill*first;};
struct Path_1403D9290{char a[0x38];unsigned short flags;};
struct MonsterData_1403D9290{char a[0x30];Path_1403D9290*path;};
struct D2UnitStrc{int type;char a4[0xC];MonsterData_1403D9290*monster;char a18[0xE8];Skills*skills;};
void sub_0000000140369A60(D2UnitStrc*,int,int,int); // 0x140369A60
__forceinline Skill*Highest(D2UnitStrc*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;auto node=u->skills->first;if(!node)return nullptr;Skill*best=nullptr;do{if(node->row->id==id&&!node->excluded){if(!best)best=node;else if(node->owner==-1)best=node;else if(best->owner!=-1&&node->level>best->level)best=node;}node=node->next;}while(node);return best;}
__forceinline Path_1403D9290*MonsterPath(D2UnitStrc*u){if(u->type==1&&u->monster)return u->monster->path;return nullptr;}
// Turns on skill 184 for a monster: refreshes it through 0x140369A60, sets the best copy's state to 4 and flags the
// monster's path (0x20).
// 0x1403D9290
void sub_00000001403D9290(D2UnitStrc*u,void*unused,int enable){if(!u||u->type!=1||!enable)return;sub_0000000140369A60(u,0xB8,1,1);auto skill=Highest(u,0xB8);if(skill)skill->state=4;MonsterPath(u)->flags|=0x20;}
