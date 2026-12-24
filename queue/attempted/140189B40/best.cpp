#include "D2Assert.h"
// Complete PlrSkills StateSkillLevel primary238, validated ordinal3. Known CUNIT player getter stays opaque; no protected body work.
struct Record {short id;};
struct Skill {Record*record;Skill*next;char gap10[0x28];int level,bonus,quantity,owner;};
struct SkillList {Skill*first;};
struct D2UnitStrc {char prefix[0x100];SkillList*skills;char gap108[0xB5];unsigned char version;};
extern int g_PlayerIndex; // 0x141DD2314
D2UnitStrc*sub_000000014006B290(int); // 0x14006B290
struct Unit_14020EC20;struct Entry_14020EC20;struct StatList;struct StatRecord;struct Record_1400DD5D0;
Entry_14020EC20*sub_000000014020EC20(Unit_14020EC20*,int); // 0x14020EC20
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int sub_000000014020BB00(StatList*,int,StatRecord*); // 0x14020BB00
int sub_00000001401B7560(unsigned char,int); // 0x1401B7560
void sub_0000000140248F70(D2UnitStrc*,int,int,int); // 0x140248F70
void sub_000000014024B4F0(D2UnitStrc*,int,int); // 0x14024B4F0
struct Unit;struct SkillBonus;
int SKILLS_GetBonusSkillLevel(Unit*,SkillBonus*,bool); // 0x14024B130
// iblis: differs source-proven identical physical Skill and Unit pointers, actual cachedOnly=false retained.
struct ExperienceRow {unsigned dwClass[8];unsigned ratio;};
struct Experience {ExperienceRow tMax,aLevels[1];};
struct D2DataTablesStrc {char prefix[0x1500];Experience*experience;};
struct D2DataTablesSlotStrc {D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141D259C0
__forceinline D2DataTablesStrc*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
inline unsigned char Version(D2UnitStrc*u){return u?u->version:0;}
inline int Value(unsigned char v,StatList*l,int stat){if(!l)return 0;auto r=sub_00000001400DD5D0(v,stat);if(!r)return 0;return sub_000000014020BB00(l,stat<<16,reinterpret_cast<StatRecord*>(r));}
// Full Skills632 GetSkillByIdAndOwner with real retail Unit assertion and true modern Skill80 fields.
inline Skill*Find(D2UnitStrc*u,int id,int owner){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;auto s=list->first;if(!s)return nullptr;while(s){if(s->record->id==id&&s->owner==owner)break;s=s->next;}return s;}
inline int Level(D2UnitStrc*u,Skill*s,int bonus){int level=0;if(u&&s){level=s->level;if(bonus&&s->owner==-1)level+=SKILLS_GetBonusSkillLevel(reinterpret_cast<Unit*>(u),reinterpret_cast<SkillBonus*>(s),false);level=level>0?level:0;int maximum=GetTables(u->version)->experience->tMax.dwClass[0];return level<maximum?level:maximum;}return 0;}
// 0x140189B40
void sub_0000000140189B40(D2UnitStrc*u,int state){if(u==sub_000000014006B290(g_PlayerIndex))return;auto list=reinterpret_cast<StatList*>(sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(u),state));if(!list)return;auto version=Version(u);int id=Value(version,list,350);int level=Value(version,list,351);auto skill=Find(u,id,-1);int current=skill?Level(u,skill,1):0;if(current==level)return;int max=sub_00000001401B7560(version,id);if(level>max){sub_0000000140248F70(u,id,max,0);sub_000000014024B4F0(u,id,level-max);}else sub_0000000140248F70(u,id,level,0);}
