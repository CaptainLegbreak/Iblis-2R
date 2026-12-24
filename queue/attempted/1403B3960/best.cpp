#include "D2Assert.h"
#include "D2R/SkillLevel.h"
// Full Game/SKILLS/Skills.cpp2801 TryIncreaseSkillLevel; actual dataset-first API and local start-dispatch retained. All notification APIs stay opaque.
struct Record_1401B7560{short id;char gap2[0x22];unsigned flags;char gap28[0x24];short start;char gap4E[0x66];short passive;char gapB6[0x15A];int points;};
struct Skill{Record_1401B7560*record;Skill*next;char gap10[0x28];int level,bonus,quantity,owner;};
struct SkillList{Skill*first;};struct StatList;struct StatRecord;struct Record_1400F94C0;
struct Game{char prefix[0x16C];unsigned lastId;};struct Client;struct PlayerData{char prefix[0xF0];Client*client;};
struct Unit{int type,cls;unsigned id;int mode;PlayerData*data;char gap18[0x70];StatList*stats;char gap90[0x48];Game*game;char gapE0[0x20];SkillList*skills;char gap108[0x24];int castId;char gap130[0x8D];unsigned char version;};
struct Tables{char prefix[0x1500];const int*pLimit_1500;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x140250EA0
void sub_00000001402544F0(Unit*,int,int); // 0x1402544F0
Skill*sub_000000014028FD60(Unit*,int); // 0x14028FD60
void sub_000000014028F7C0(Unit*,bool); // 0x14028F7C0
int sub_0000000140292180(Unit*,Skill*,int); // 0x140292180
// iblis: differs full source-proven Unit/Skill actual pointer roles and allthree slots retained; existing older registry names are views of same pointers.
void sub_000000014028F470(Unit*,int,int); // 0x14028F470
void sub_00000001403640F0(Game*,Unit*); // 0x1403640F0
void sub_000000014029D1C0(void*,int,int); // 0x14029D1C0
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct Target_14035EB80;struct D2UnitStrc;
void sub_000000014035C020(Target_14035EB80*,D2UnitStrc*,unsigned short,unsigned char,int); // 0x14035C020
// Established canonical notification from matched3BB070; sender body never inspected/adapted.
using StartFn=int(*)(Game*,Unit*,int,int);
extern StartFn g_SkillStart[]; // 0x14164C710
// Existing source-validated SkillSrvStart table role; current wrapper's bound90 retained. No new callback entries read or reconstructed.
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline int Level(Unit*u,Skill*s,int bonus){if(!u||!s)return 0;int level=s->level;if(bonus&&s->owner==-1)level+=sub_0000000140292180(u,s,0);return SKILLS_CapSkillLevel(level,GetTables(u->version));}
__forceinline Skill*Find(Unit*u,int id){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;auto skill=list->first;if(!skill)return nullptr;while(skill){if(skill->record->id==id&&skill->owner==-1)break;skill=skill->next;}return skill;}
__forceinline int Base(Unit*u,int id){if(!u)return 0;auto record=sub_00000001400F94C0(u->version,id);if(!record)return 0;auto list=u->stats;if(!list)return 0;return sub_0000000140250EA0(list,id<<16,reinterpret_cast<StatRecord*>(record));}
inline unsigned char Version(Unit*u){if(u)return u->version;return 0;}
inline unsigned NextId(Game*g){if(!g)return 0xFFFFFFFFu;g->lastId=g->lastId==0x7FFFFFFEu?1:g->lastId+1;return g->lastId;}
// 0x1403B3960
int sub_00000001403B3960(unsigned char version,Unit*u,int id){auto row=sub_000000014006CD90(version,id);if(!row)return 0;int required=1;if(row->points!=-1){int level=0;auto skill=Find(u,id);if(skill)level=Level(u,skill,1);required=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->points,id,level);}if(Base(u,5)<required)return 0;sub_00000001402544F0(u,5,-required);auto skill=sub_000000014028FD60(u,id);sub_000000014028F7C0(u,true);if(u&&u->type==0)sub_00000001403640F0(u->game,u);auto startRow=sub_000000014006CD90(Version(u),id);if(!skill){sub_00000001402544F0(u,5,required);return 0;}if(startRow&&(startRow->flags&0x10)&&static_cast<unsigned short>(startRow->start)<=90){auto fn=g_SkillStart[startRow->start];if(fn){D2_ASSERT(u);unsigned next=NextId(u->game);int previous=u->castId;u->castId=next;fn(u->game,u,id,skill->level);u->castId=previous;}}int level=Level(u,skill,0);Client*client=u&&u->type==0?u->data->client:nullptr;sub_000000014035C020(reinterpret_cast<Target_14035EB80*>(client),reinterpret_cast<D2UnitStrc*>(u),static_cast<unsigned short>(id),static_cast<unsigned char>(level),0);auto passive=sub_000000014006CD90(version,id);if(passive&&passive->passive>0)sub_000000014029D1C0(u,passive->passive,1);sub_000000014028F470(u,id,0);return 1;}
