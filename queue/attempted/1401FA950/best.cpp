// Complete primary ClientSkillsMon.cpp1020, validated ClientStart52 prefix mapping.
// Real States/StatList helpers from primary Items7289/StatsEx; current variable-tail
// state flags and DWORD dataset count independently established by ordinary callers.
#include "D2Assert.h"
struct Used{char gap[0x24];int param;};struct List{char gap[0x18];Used*used;};
struct Stats{char gap[0x1C];unsigned flags;};
struct Unit{int type,id;char gap8[0x88-8];Stats*stats;char gap90[0x100-0x90];List*skills;char gap108[0x128-0x108];unsigned flagsEx;char gap12C[0x1BD-0x12C];unsigned char version;};
struct Skill{char gap[0x194];int delayCalc;};struct State{char gap[0x12];unsigned char flags;};
struct Clock{char gap[8];unsigned tickMillis;};extern Clock* g_Clock; // 0x0000000141E11688
struct Tables{char gap[0x2D0];int stateCount;};struct Slot{Tables*tables;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141E14C40
Skill* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
State* sub_00000001401B75D0(unsigned char,int); // 0x00000001401B75D0
void sub_00000001402AA2B0(Unit*); // 0x00000001402AA2B0
int sub_00000001402C1610(unsigned char,Unit*,int,int,int); // 0x00000001402C1610
// iblis: differs same current skill/state/unit prefixes, true five-slot formula API retained.
__forceinline unsigned char Version(Unit*u){unsigned char version;if(!u)version=0;else version=u->version;return version;}
__forceinline int Count(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->stateCount;}
__forceinline unsigned* StateFlags(Stats*s){return reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(s)+0xB30);}
// iblis: differs actual source variable-tail state flags view; no assumed fixed tail extent.
__forceinline Used*UsedSkill(Unit*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
// Actual source raw-mask predicate returns retained.
__forceinline int StatCheck(Unit*u,int state){if(!u)return 0;auto stats=u->stats;if(!stats)return 0;if(!(stats->flags&0x80000000))return 0;return StateFlags(stats)[state>>5]&(1u<<(state&31));}
__forceinline int Check(Unit*u,int state){int result=0;if(u)switch(u->type){case 0:case 1:case 3:if(state>=0&&state<Count(Version(u)))result=StatCheck(u,state);break;}return result;}
__forceinline void StatToggle(Unit*u,int state,int set){if(u){auto stats=u->stats;if(stats&&(stats->flags&0x80000000)){unsigned bit=1u<<(state&31);unsigned old=StateFlags(stats)[state>>5]&bit;if(set)StateFlags(stats)[state>>5]|=bit;else StateFlags(stats)[state>>5]&=~bit;if(!old){if(!set)return;}else{if(set)return;}unsigned char version=Version(u);StateFlags(stats)[(state>>5)+(Count(version)+31)/32]|=bit;auto row=sub_00000001401B75D0(version,state);if(row){if(set){if(row->flags&2)u->flagsEx|=8;}}}}}
__forceinline void Toggle(Unit*u,int state,int set){if(state>=0&&state<Count(Version(u))){StatToggle(u,state,set);sub_00000001402AA2B0(u);}}
// 0x00000001401FA950
int sub_00000001401FA950(Unit*u,int skillId,int level){unsigned char version=Version(u);auto record=sub_000000014006CD90(version,skillId);if(!record)return 0;auto used=UsedSkill(u);if(!used)return 0;int delay=sub_00000001402C1610(version,u,record->delayCalc,skillId,level);if(delay<1)delay=1;
 // Current clock is milliseconds: exact observed DWORD wrap of forty ticks per formula frame.
 used->param=(int)(g_Clock->tickMillis+40u*(unsigned)delay);
 if(!Check(u,12))Toggle(u,12,1);return 1;}




