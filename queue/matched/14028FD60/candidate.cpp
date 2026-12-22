#include <vcruntime_new.h>
extern "C" void* __cdecl memset(void*,int,size_t);
#pragma intrinsic(memset)
struct Record_1401B7560{char gap0[0x30];signed char anim,monsterAnim;char gap32[0x82];short passive;};
struct Skill{Record_1401B7560*record;Skill*next;int mode;unsigned flags;int exports[2];unsigned x,y,param3,param4;unsigned modernParameters[2];int level,bonus,quantity,owner,charges,exclude;};
static_assert(sizeof(Skill)==80,"actual matched pool slot extent");
struct SkillList{Skill*first;};struct Unit{int type,cls;char gap8[0xF8];SkillList*skills;char gap108[0xB5];unsigned char version;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs actual Skills record consumedanim30/31/passiveB4.
int sub_00000001401B7560(unsigned char,int); // 0x1401B7560
struct Node_0000000140297050;
Node_0000000140297050*sub_0000000140297050(); // 0x140297050
// Actual matched shared80B pool allocation; placement begins the Skill lifetime.
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void sub_000000014028F470(Unit*,int,int); // 0x14028F470
// Source-known ordinary RefreshSkill stays OPAQUE with all3 actualslots; no downstream body work.
__forceinline int Passive(unsigned char v,int id){auto r=sub_000000014006CD90(v,id);if(!r)return 0;if(r->passive<=0)return 0;return r->passive;}
// Complete primary Common/SKILLS/Skills.cpp3759 AddSkill; modern sharedpool and
// 80B layout corroborated by matched297050 +whole current388B caller.
// 0x14028FD60
Skill*sub_000000014028FD60(Unit*u,int id){if(!u)return nullptr;auto row=sub_000000014006CD90(u->version,id);if(!row)return nullptr;int passive=Passive(u->version,id);if(passive)sub_000000014029D1C0((D2UnitStrc*)u, passive, 1);auto list=u->skills;if(!list)return nullptr;auto skill=list->first;while(skill&&(skill->record!=row||skill->owner!=-1))skill=skill->next;
 if(!skill){skill=new(sub_0000000140297050())Skill;memset(skill,0,sizeof(*skill));skill->record=row;if(u->type==1)skill->mode=row->monsterAnim;else if(u->type==0&&u->cls==6&&id==5)skill->mode=16;else skill->mode=row->anim;skill->level=1;skill->owner=-1;skill->next=nullptr;auto previous=list->first;if(previous){while(previous->next)previous=previous->next;previous->next=skill;}else list->first=skill;sub_000000014028F470(u,id,0);return skill;}
 const int level=skill->level;if(level<sub_00000001401B7560(u->version,id)||u->type==1)skill->level=level+1;sub_000000014028F470(u,id,0);return skill;}

