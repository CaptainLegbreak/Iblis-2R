#include "D2Assert.h"
struct SkillRow{short id;};struct Skill{SkillRow*row;Skill*next;char a10[4];unsigned flags;char a18[0x14];int x,y;char a2C[0xC];int level;char a3C[8];int owner;char a48[4];int excluded;};
struct Skills{Skill*first;};struct Path;
struct D2UnitStrc{int type;char a4[0x34];Path*path;char a40[0xC];unsigned seqFrame,seqFrameCopy;char a54[0x10];int frameCount;char a68[0x98];Skills*skills;};
int sub_0000000140190620(D2UnitStrc*u,int id,int incoming3);   // 0x0000000140190620
// Current ordinary collision-finish extraction: complete primary SkillsBar870 flags3 branch, actual three slots(unit,skillId,0) retained. Opaque body; no downstream implementation.
__forceinline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
__forceinline Skill*Highest(D2UnitStrc*u,int id){if(!u->skills)return nullptr;auto node=u->skills->first;if(!node)return nullptr;Skill*best=nullptr;do{if(node->row->id==id&&!node->excluded){if(!best)best=node;else if(node->owner==-1)best=node;else if(best->owner!=-1&&node->level>best->level)best=node;}node=node->next;}while(node);return best;}
__forceinline void Frame(D2UnitStrc*u,int frame){const auto next=(u->seqFrame&0xFF)+(frame<<8);u->seqFrame=next;u->seqFrameCopy=next;}
// Full primary SkillsBar.cpp870 and actual modern extraction of ordinary collision-finish branch. No modified checks or ABI omission.
// 0x140190500
int sub_0000000140190500(D2UnitStrc*u,int id,int level){auto path=GetPath(u);auto skill=Highest(u,id);if(!skill||!path)return 0;const auto flags=skill->flags;if((flags&3)==3)sub_0000000140190620(u, id, 0);else if(flags&1){Frame(u,3);u->frameCount=0x500;}return 1;}
