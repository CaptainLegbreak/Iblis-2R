#include "D2Assert.h"
#include "D2R/SkillLevel.h"
// Primary CommonSkills3554; actual modern two-state/per-skill delay branch and second delay formula preserved.
struct Record_1401B7560{short id;char gap2[0x232];int delay,otherDelay;};
struct D2SkillStrc{Record_1401B7560*record;char gap8[0x30];int level,bonus,quantity,owner;};
struct StatList{char prefix[0x1C];int flags,state;char gap24[0x44];StatList*previous;};
struct Stats{char prefix[0x1C];int flags;char gap20[0xB0];StatList*last,*set;};
struct D2UnitStrc{int type;char gap4[0x84];Stats*stats;char gap90[0x12D];unsigned char version;};
struct Tables{char gap0[0x2D0];int states;char gap2D4[0x122C];const int*pLimit_1500;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
struct Record_1400F94C0;struct StatRecord;
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x140250EA0
int sub_0000000140292180(D2UnitStrc*,D2SkillStrc*,int); // 0x140292180
// iblis: differs proven actual Unit/Skill roles and allthree physical inputs, ordinary opaque bonus API.
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline int Level(D2UnitStrc*u,D2SkillStrc*s){int n=0;if(u&&s){n=s->level;if(s->owner==-1)n+=sub_0000000140292180(u,s,0);return SKILLS_CapSkillLevel(n,GetTables(u->version));}return 0;}
inline int Type(D2UnitStrc*u){if(u)return u->type;return 6;}
inline int Player(D2UnitStrc*u){return Type(u)==0;}
__forceinline int Check(D2UnitStrc*u,int state){if(u)switch(Type(u)){case 0:case 1:case 3:if(state>=0&&state<GetTables(u->version)->states){auto list=u->stats;return list&&list->flags<0&&(reinterpret_cast<unsigned*>(reinterpret_cast<char*>(list)+0xB30)[state>>5]&(1u<<(state&31)))!=0;}default:return 0;}return 0;}
__forceinline StatList*Find(D2UnitStrc*u,int state){auto stats=u->stats;if(!stats)return nullptr;if(stats->flags>=0)return nullptr;auto p=stats->last;while(p){if(p->state==state)return p;p=p->previous;}p=stats->set;while(p){if(p->state==state)return p;p=p->previous;}return nullptr;}
__forceinline int Value(unsigned char v,StatList*l,int stat,unsigned short layer){if(!l)return 0;auto record=sub_00000001400F94C0(v,stat);if(!record)return 0;return sub_0000000140250EA0(l,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
// 0x140290BE0
int sub_0000000140290BE0(D2UnitStrc*u,D2SkillStrc*s){if(!Player(u))return 1;auto version=u->version;if(Check(u,185)){auto list=Find(u,185);if(list){unsigned short id=s?static_cast<unsigned short>(s->record->id):0;if(Value(version,list,359,id)>0)return 0;}}if(!Check(u,121))return 1;auto row=s?s->record:nullptr;if(!row)return 1;int delay=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->delay,s->record->id,Level(u,s));int other=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->otherDelay,s->record->id,Level(u,s));return delay<=0&&other<=0;}
