#include "D2Assert.h"
#include "D2R/SkillLevel.h"
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct Unit;struct Skill;struct Inventory;
struct ItemData{char gap[0x18];unsigned flags;};
struct StatList{char gap0[0x1C];int flags;char gap20[0xB1C];unsigned stateWord3;};
struct Unit{int type,classId,id,mode;ItemData*data;char gap18[0x70];StatList*stats;Inventory*inventory;char gap98[0x68];struct SkillList*skills;char gap108[0xB5];unsigned char version;};
struct SkillDesc{short id;char gap2[0x1BE];int damage,levelDamage;};
struct Skill{SkillDesc*record;Skill*next;char gap10[0x28];int level,bonus,quantity,owner,charges;};
struct SkillList{Skill*first;};
struct ItemRow{char gap0[0x10F];unsigned char minDamage,maxDamage;char gap111[5];short strength,dexterity;};
struct Tables{char gap0[0x2D0];int stateCount;char gap2D4[0x6C];const unsigned*blue,*red;char gap350[0x11B0];const int*pLimit_1500;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
struct Grid{char gap[0x18];Unit**items;};
struct BodyGridInfo{unsigned char width,height;};
extern const BodyGridInfo gBodyGrid; // 0x141995918
struct String_140035890{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_140035890&assign(const char*,unsigned long long); // 0x140069E00
};
struct StatRecord;
StatRecord*StatRow(unsigned char,int); // 0x1400F94C0
// iblis: differs equivalent partial StatCost view, same complete canonical lookup.
int Total(StatList*,int,StatRecord*); // 0x140250F10
// iblis: differs source-proven StatList projection, all canonical inputs retained.
ItemRow*ItemRecord(unsigned char,int); // 0x14025BCE0
// iblis: differs source-proven actual partial item-row projection.
SkillDesc*SkillRecord(unsigned char,int); // 0x14006CD90
// iblis: differs actual Skills record projection.
Inventory*sub_000000014027D6D0(Unit*); // 0x14027D6D0
Grid*INVENTORY_GetGrid(Inventory*,unsigned long long,const BodyGridInfo*); // 0x140285100
// iblis: differs source-proven equivalent Grid and two-byte grid-info projection, all three inputs retained.
int ITEMSIsA(Unit*,int); // 0x140273980
int BonusSkill(Unit*,Skill*,int); // 0x140292180
// iblis: differs full source Unit/Skill aliases; all three ordinary API inputs retained.
int SKILLS_GetMinPhysDamage(unsigned char,Unit*,int,int,int); // 0x140292F40
// iblis: differs equivalent Unit alias, all five inputs retained.
int SKILLS_GetMaxPhysDamage(unsigned char,Unit*,int,int,int); // 0x140293180
// iblis: differs equivalent Unit alias, all five inputs retained.
int STATES_CheckStateMaskFlagsOnUnit(Unit*,const unsigned*); // 0x14029D720
// iblis: differs source-known full Items DamBlue/DamRed mask wrappers, canonical two inputs opaque.
void sub_0000000140203970(char*,int,int); // 0x140203970
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT((unsigned char)(v-1)<=2);return g_aDataTables[v].tables;}
__forceinline int UnitStat(Unit*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto row=StatRow(u->version,stat);if(!row)return 0;return Total(list,stat<<16,row);}
__forceinline unsigned char Version(Unit*u){return u?u->version:0;}
__forceinline bool ItemFlag(Unit*u,unsigned flag){return u&&u->type==4&&u->data&&(u->data->flags&flag)!=0;}
__forceinline bool CanEquip(Unit*u){return u&&!ItemFlag(u,0x100)&&!ItemFlag(u,0x4000);}
__forceinline Unit*BodyItem(Inventory*inv,int loc){if(!inv||*reinterpret_cast<unsigned*>(inv)!=0x1020304)return nullptr;auto grid=INVENTORY_GetGrid(inv,0,&gBodyGrid);return grid?grid->items[loc]:nullptr;}
__forceinline bool Shield(Inventory*inv,Unit**output){if(!inv)return false;if(output)*output=nullptr;auto item=BodyItem(inv,4);if(CanEquip(item)&&ITEMSIsA(item,51)){if(output)*output=item;return true;}item=BodyItem(inv,5);if(CanEquip(item)&&ITEMSIsA(item,51)){if(output)*output=item;return true;}return false;}
__forceinline short Strength(Unit*item){if(item&&item->type==4){auto row=ItemRecord(item->version,item->classId);if(row&&row->strength!=1)return row->strength;}return 100;}
__forceinline short Dexterity(Unit*item){if(item&&item->type==4){auto row=ItemRecord(item->version,item->classId);if(row&&row->dexterity!=1)return row->dexterity;}return 100;}
__forceinline bool State(Unit*u,int state){if(u){switch(u->type){case 0:case 1:case 3:if(state<GetTables(u->version)->stateCount){auto list=u->stats;return list&&list->flags<0&&(list->stateWord3&(1u<<(state&31)))!=0;}break;}}return false;}
__forceinline Skill*FindSkill(Unit*u,int id,int owner){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;for(auto s=list->first;s;s=s->next){if(s->record->id==id&&s->owner==owner)return s;}return nullptr;}
__forceinline int Level(Unit*u,Skill*s){int level=0;if(u&&s){level=s->level;if(s->owner==-1)level+=BonusSkill(u,s,0);return SKILLS_CapSkillLevel(level,GetTables(u->version));}return 0;}
__forceinline int RangeBonus(unsigned char v,int id,int level){auto row=SkillRecord(v,id);if(!row||level<=0)return 0;return row->damage+(level-1)*row->levelDamage;}
__forceinline void DamageText(String_140035890*out,int minimum,int maximum){if(minimum>=maximum)maximum=minimum+1;char text[32];sub_0000000140203970(text,minimum,maximum);out->assign(text,*text?strlen(text):0);}
// Complete primary SkillDesc.cpp3147..3212 and full Inventory2386/2706 shield hierarchy.
// Modern extracted formatting interface: dataset added; output String/color replace coordinates,
// original Y remains genuinely unused in slot7. All eight actual formals retained.
// 0x14020A950
void SKILLDESC_DrawThrowDamage(unsigned char version,Unit*unit,Skill*skill,SkillDesc*record,int skillLevel,String_140035890*out,int originalY,int*color){
 if(!skill||!record)return;Unit*item;if(!Shield(sub_000000014027D6D0(unit),&item))return;
 auto itemRow=ItemRecord(version,item?item->classId:-1);int minimum=itemRow->minDamage,maximum=itemRow->maxDamage;
 auto throwSkill=FindSkill(unit,117,-1);if(throwSkill&&State(unit,101)){int level=Level(unit,throwSkill);minimum+=SKILLS_GetMinPhysDamage(version,unit,117,level,1)>>8;maximum+=SKILLS_GetMaxPhysDamage(version,unit,117,level,1)>>8;}
 *color=0;int bonus=RangeBonus(version,record->id,skillLevel);
 int factor=Strength(item);if(factor)bonus+=UnitStat(unit,0)*factor/100;factor=Dexterity(item);if(factor)bonus+=UnitStat(unit,2)*factor/100;
 bonus+=UnitStat(unit,25);const int minPercent=UnitStat(unit,18),maxPercent=UnitStat(unit,17);
 if(STATES_CheckStateMaskFlagsOnUnit(unit,GetTables(Version(unit))->blue))*color=3;
 if(STATES_CheckStateMaskFlagsOnUnit(unit,GetTables(Version(unit))->red))*color=1;
 if(bonus<=-90)bonus=-90;DamageText(out,minimum+(bonus*minimum+minPercent)/100,maximum+(bonus*maximum+maxPercent)/100);
}
