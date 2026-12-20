// FullprimaryCommonSkills3218 D2Common_11024; exactThrow3B16C0/3B18B0 andsupplied430610.cpp prove5moderninputs. ActualR8 isnullableSkill pointer, notweakoldintdeclaration.
#include "D2Assert.h"
struct Stat{unsigned short layer,id;int value;};
struct StatList{char gap[0x1C];int flags;};
struct Record{char gap[0x34];unsigned char targetState;char gap35[3];short itemType;};
struct Skill{Record*row;};struct SkillList{char gap[0x18];Skill*used;};
struct D2UnitStrc{char gap[0x88];StatList*stats;char gap90[0x70];SkillList*skills;char gap108[0xB5];unsigned char version;};
struct Tables{char gap[0x1370];int itemTypes;char gap1374[12];int stride;char gap1384[4];unsigned*ancestry;};
struct Slot{Tables*data;void*unused;};extern Slot g_aDataTables[]; // 0x141E14C40
int sub_0000000140256420(StatList*,int,Stat*,int); // 0x140256420
int sub_000000014026FA00(D2UnitStrc*); // 0x14026FA00
int sub_0000000140273980(D2UnitStrc*,int); // 0x140273980
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline Skill*Used(D2UnitStrc*u){D2_ASSERT(u);auto p=u->skills;if(!p)return nullptr;return p->used;}
inline bool TypeIsA(unsigned char version,int source,int target){if(source<0||target<0)return false;D2_ASSERT(version>=1&&version<=3);auto t=g_aDataTables[version].data;if(source>=t->itemTypes||target>=t->itemTypes)return false;auto index=source*t->stride;return (t->ancestry[index+(target>>5)]&(1u<<(target&31)))!=0;}
inline int CopyStats(D2UnitStrc*u,int stat,Stat*out,int capacity){D2_ASSERT(u);auto list=u->stats;if(!list||list->flags>=0)return 0;return sub_0000000140256420(list,stat,out,capacity);}
// 0x140294340
int SKILLS_GetThrowingMasteryBonus(D2UnitStrc*u,D2UnitStrc*item,Skill*skill,int mode,int*hasBonus){Stat stats[32];if(hasBonus)*hasBonus=0;if(!item)return 0;if(!skill){skill=Used(u);if(!skill)return 0;}if(!sub_000000014026FA00(item))return 0;auto row=skill->row;if(!row)return 0;const short itemType=row->itemType;if(itemType<=0||!TypeIsA(Version(u),itemType,48)||row->targetState!=2)return 0;int stat;switch(mode){case 0:stat=345;break;case 1:stat=346;break;case 2:stat=347;break;case 3:stat=166;break;case 4:stat=206;break;case 5:stat=207;break;case 6:stat=203;break;default:return 0;}long long count=CopyStats(u,stat,stats,32);int value=(-2147483647-1);for(long long i=0;i<count;++i){if(sub_0000000140273980(item,stats[i].layer)&&stats[i].value>value)value=stats[i].value;}if(hasBonus)*hasBonus=1;return value==(-2147483647-1)?0:value;}
