#include "D2Assert.h"
// Full primarySkills1252 bonus-level calculation; actual modern cached-bonus-only flag and mercenary class-bonus extension retained as explicit ordinary retail deltas.
struct Stats{char u0[0x1c];int flags;};struct Record_1400DD5D0;struct StatRecord;
struct Unit{int type,cls;char u8[0x80];Stats*stats;char u90[0x94];unsigned flags;char u128[0x95];unsigned char version;};
struct SkillRecord{short id;char u2[0x2a];signed char charClass;char u2d[0x257];unsigned char element;};
struct Skill{SkillRecord*record;char u8[0x30];int level,bonus;};struct Desc{char u0[2];signed char page;};struct ClassRecord{char u0[0x8c];signed char playerClass;};
struct Tables{char u0[0x2d0];int states;char u2d4[0xf1c];int skills;};struct Slot{Tables*t;void*unused;};extern Slot g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs actual16B bank and source-known DWORD SkillCount11F0/StateCount2D0 prefixes.
Record_1400DD5D0* GetStatRecord(unsigned char,int); // 0x1400DD5D0
int GetTotal(Stats*,int,StatRecord*); // 0x14020BB70
// iblis: differs same actual stat-list pointer identity, canonical scalar record view unchanged.
int Value(Unit*,int,unsigned short); // 0x14020E750
// iblis: differs same real Unit consumed by existing null-safe stat getter.
Desc* GetDesc(unsigned char,int); // 0x14006E6C0
ClassRecord* GetClassRecord(unsigned char,int,int); // 0x14026DE80
// Opaque ordinary dataset/expansion/class lookup established by complete current bonus caller; only actual signed class byte8C consumed, no callee body or other record identity inferred.
__forceinline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
inline unsigned* StateBits(Stats*s){return reinterpret_cast<unsigned*>(reinterpret_cast<char*>(s)+0xb30);}
inline int RawState(Unit*u,int state){if(!u)return 0;auto list=u->stats;if(!list)return 0;if(!(list->flags&0x80000000u))return 0;return StateBits(list)[state>>5]&(1u<<(state&31));}
inline int CheckState(Unit*u,int state){if(u)switch(u->type){case 0:case 1:case 3:if(state>=0&&state<GetTables(u->version)->states)return RawState(u,state);}return 0;}
inline int Shrine(Unit*u){int bonus=0;if(CheckState(u,134))bonus+=2;return bonus;}
inline int TotalValue(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=GetStatRecord(u->version,stat);if(!record)return 0;return GetTotal(list,(stat<<16)+layer,(StatRecord*)record);}
inline int Mercenary(Unit*u){return u&&u->type==1&&(u->flags&0x200);}
inline int ClassId(Unit*u){if(u)return u->cls;return -1;}
// 0x000000014024B130
int SKILLS_GetBonusSkillLevel(Unit*u,Skill*s,bool cachedOnly){if(!s||!s->record)return 0;auto row=s->record;unsigned char version=u?u->version:0;int id=row->id;if(id<0||id>=GetTables(version)->skills)return 0;int level=s->bonus;if(cachedOnly)return level;level+=Shrine(u);level+=TotalValue(u,127,0);bool merc=Mercenary(u);int cls=ClassId(u);if(merc){auto info=GetClassRecord(u->version,u->version!=1,u->cls);cls=(info&&info->playerClass>=0)?info->playerClass:8;}
 if(cls<8&&((u&&u->type==0)||merc)){if(row->charClass==cls){level+=Value(u,83,(unsigned short)cls);auto desc=GetDesc(version,id);if(desc->page)level+=Value(u,188,(unsigned short)(cls*8+desc->page-1));int value=Value(u,97,(unsigned short)id);if(value>3)value=3;level+=value;}else level+=Value(u,97,(unsigned short)id);}else{if(s->level<=0)level+=Value(u,97,(unsigned short)id);else{int value=Value(u,97,(unsigned short)id);if(value){if(value>3)value=3;level+=value;}}}
 unsigned char element=row->element;if(element>0)level+=Value(u,126,element);return level+Value(u,107,(unsigned short)id);}
