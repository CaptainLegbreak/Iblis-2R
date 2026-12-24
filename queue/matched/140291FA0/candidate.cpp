// Complete Common/SKILLS/Skills.cpp3018 mana check; actual parent extracts HP/Mana snapshots as inputs3/4.
#include "D2Assert.h"
#include "D2R/SkillLevel.h"
struct Record_1401B7560{char gap0[0x4E];short serverDo;char gap50[0x1D8];unsigned char manaShift;char gap229;short mana,levelMana;};
struct D2SkillStrc{Record_1401B7560*record;char gap8[0x30];int level,bonus,quantity,owner,charges;};
struct Stats{char gap0[0x1C];int flags;char gap20[0xB1C];unsigned bloodManaWord;};
struct D2UnitStrc{int type;char gap4[0x84];Stats*stats;char gap90[0x98];unsigned flagsEx;char gap12C[0x91];unsigned char version;};
struct Tables{char gap0[0x2D0];int states;char gap2D4[0x122C];const int*pLimit_1500;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
int sub_0000000140292180(D2UnitStrc*,D2SkillStrc*,int); // 0x140292180
// iblis: differs complete primary GetBonusSkillLevel and matched0CCF60/0D9480 prove actual Unit/Skill pointer roles; registry Game/Entry names are older views of the same two physical pointers. All three input slots retained, body opaque.
// Existing matched0CCF60/0D9480 prove full3-slot ordinary bonus API, retained opaque.
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline int Level(D2UnitStrc*u,D2SkillStrc*s,int bonus){int level=0;if(u&&s){level=s->level;if(bonus&&s->owner==-1)level+=sub_0000000140292180(u,s,0);return SKILLS_CapSkillLevel(level,GetTables(u->version));}return 0;}
__forceinline int BloodMana(D2UnitStrc*u){if(!u)return 0;switch(u->type){case 0:case 1:case 3:if(114<GetTables(u->version)->states){auto p=u->stats;return p&&p->flags<0&&(p->bloodManaWord&0x40000)!=0;}default:return 0;}}
__forceinline int Shifted(D2UnitStrc*u){if(u)return (u->flagsEx&8)!=0;return 0;}
// Fouractual current assertion sites retained: skill, levelversion, record, stateversion.
// 0x140291FA0
bool sub_0000000140291FA0(D2UnitStrc*u,D2SkillStrc*s,int currentHP,int currentMana){D2_ASSERT(s);if(s->owner!=-1){if(s->charges>0)return true;return false;}auto row=s->record;int level=Level(u,s,1)-1;D2_ASSERT(row);if(level<0)level=0;const int required=(row->mana+level*row->levelMana)<<row->manaShift;if(BloodMana(u))return currentHP>=required;if(row->serverDo==0x74&&Shifted(u))return true;if(currentMana>=required)return true;return false;}
