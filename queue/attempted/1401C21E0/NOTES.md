
## 2r-lanes0406-esk (esk), 2026-12-24 04:56:48Z

# Weapon-damage helper: complete source negative

Whole primary SkillDesc.cpp1907..2025 plus full Items.cpp1921/1938 strength/dex getters, source DamBlue/DamRed wrappers7546/7552 and source-known full UnitStat inline hierarchy. Direct APIs all ordinary known roles: row lookup, stat total, inventory/left weapon/wield mode, mastery, progressive bonus, state-mask flags. All APIs remain opaque; no downstream protected implementation, networking, loader or unknown-body inspection.

Modern labelled nine-input physical interface is unit,min*,max*,color*,bonus,add,Skill*,srcDam,item; the classic bStatBonus0 branch is removed specialization (all primary TU calls pass0) and caller-unused success return removed. Every current argument used is retained, no invented unused carrier. Local modern stat185/186 additions and same known row srcDam24D/flags24/strength116/dex118 explicitly labelled partial views. Two actual dataset retail assertion sites retained through full known wrappers. All min/max locals assigned on every branch; incoming min/max pointers retain source input/output semantics, no invented initialization.

Normal claim terminal0 then separate JSON ownership check before writes/compile. Prior aggregate1 only other-chat UNTRIED converted draft, no retained attempted folder or work tries.

Two complete source bodies: first1947raw/1933normalized vs1957 broad GPR/frame/save/branch-order/field getter phases; dataset snapshot ahead of item arm1929raw/1915normalized worsened. First source restored from stock best. The two dropped setups are only normal FOG message LEAs, not an API argument omission. No EQUAL or equivalence claim, no flags/padding/clobber/alias/home forcing, no RA grammar probes. Full negative second snapshot preserved separately externally.

Complete preferred source follows.

```cpp
#include "D2Assert.h"
struct StatList;struct Inventory;struct ItemData;
struct D2UnitStrc{int type,classId,id,mode;ItemData*data;char p18[0x70];StatList*stats;Inventory*inventory;char p98[0x125];unsigned char version;};
struct D2SkillsTxt{char p0[0x24];unsigned flags;char p28[0x225];unsigned char srcDam;};
struct D2SkillStrc{D2SkillsTxt*record;};
struct D2ItemsTxt{char p0[0x116];short strength,dexterity;};
struct StatRecord;struct Tables{char p0[0x340];const unsigned*blue,*red;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
StatRecord*StatRow(unsigned char,int); // 0x00000001400DD5D0
// iblis: differs equivalent partial ItemStatCost view; complete canonical lookup unchanged.
int Total(StatList*,int,StatRecord*); // 0x000000014020BB70
// iblis: differs equivalent actual StatList/ItemStatCost pointer aliases.
D2ItemsTxt*ItemRow(unsigned char,int); // 0x0000000140214DE0
// iblis: differs equivalent actual item-row partial projection; same canonical lookup.
Inventory*sub_0000000140236970(D2UnitStrc*); // 0x0000000140236970
D2UnitStrc*sub_000000014023FBB0(Inventory*); // 0x000000014023FBB0
int sub_0000000140241B30(D2UnitStrc*,Inventory*,unsigned char); // 0x0000000140241B30
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc*,D2UnitStrc*,D2SkillStrc*,int); // 0x000000014024D610
int SKILLDESC_SumProgressiveBonus(); // 0x00000001401C0280
int STATES_CheckStateMaskFlagsOnUnit(D2UnitStrc*,const unsigned*); // 0x0000000140255A00
// iblis: differs source-identified ordinary state-mask API; full Items.cpp DamBlue/DamRed wrappers and current two-input calls independently establish role, callee opaque.
inline unsigned char Version(D2UnitStrc*unit){return unit?unit->version:0;}
inline Tables*GetTables(unsigned char version){D2_ASSERT((unsigned char)(version-1)<=2);return g_aDataTables[version].tables;}
inline int UnitStat(D2UnitStrc*unit,int stat){if(!unit)return 0;auto list=unit->stats;if(!list)return 0;auto row=StatRow(unit->version,stat);if(!row)return 0;return Total(list,stat<<16,row);}
inline short StrengthBonus(D2UnitStrc*item){if(item&&item->type==4){auto row=ItemRow(item->version,item->classId);if(row&&row->strength!=1)return row->strength;}return 100;}
inline short DexterityBonus(D2UnitStrc*item){if(item&&item->type==4){auto row=ItemRow(item->version,item->classId);if(row&&row->dexterity!=1)return row->dexterity;}return 100;}
inline bool Blue(D2UnitStrc*unit){return STATES_CheckStateMaskFlagsOnUnit(unit,GetTables(Version(unit))->blue)!=0;}
inline bool Red(D2UnitStrc*unit){return STATES_CheckStateMaskFlagsOnUnit(unit,GetTables(Version(unit))->red)!=0;}
// Full primary SkillDesc.cpp1907..2025 + Items.cpp1921/1938/7546/7552 and canonical full UnitStat hierarchy.
// Labelled modern nine-input specialization/reordering: unit,min,max,color,bonus,add,skill,srcDam,item.
// The original bStatBonus branch is fixed0 (every call in the complete primary TU supplies0), and unused
// success return is removed. Source values are retained; no fabricated formal or carrier is used.
// Current local delta adds stat185/186 before source scaling; known stat APIs stay opaque.
// 0x00000001401C21E0
void SKILLDESC_GetWeaponDamage(D2UnitStrc*unit,int*minimum,int*maximum,int*color,int bonus,int add,D2SkillStrc*skill,int sourceDamage,D2UnitStrc*item){
 if(!skill)return;auto record=skill->record;if(!record)return;
 auto inventory=sub_0000000140236970(unit);if(!inventory)return;
 if(!item)item=sub_000000014023FBB0(inventory);
 int minDamage,maxDamage;
 if(item){ItemRow(Version(unit),item->classId);if(sub_0000000140241B30(unit,inventory,0)!=2){minDamage=UnitStat(unit,21);maxDamage=UnitStat(unit,22);}else{minDamage=UnitStat(unit,23);maxDamage=UnitStat(unit,24);}}
 else{minDamage=UnitStat(unit,21)+1;maxDamage=UnitStat(unit,22)+2;}
 minDamage+=UnitStat(unit,185);maxDamage+=UnitStat(unit,186);
 if(!sourceDamage)sourceDamage=record->srcDam;
 if(sourceDamage!=128){minDamage=minDamage*sourceDamage/128;maxDamage=maxDamage*sourceDamage/128;}
 if(sourceDamage){if(minDamage<1)minDamage=1;*minimum+=minDamage;if(maxDamage<2)maxDamage=2;*maximum+=maxDamage;}
 bonus+=UnitStat(unit,25);bonus+=SKILLS_GetWeaponMasteryBonus(unit,item,skill,1);
 const int minPercent=UnitStat(unit,18);const int maxPercent=UnitStat(unit,17);
 if(record->flags&8){int progressive=SKILLDESC_SumProgressiveBonus();if(progressive){bonus+=progressive;*color=3;}}
 int damage=0;
 if(item){int factor=StrengthBonus(item);if(factor)bonus+=UnitStat(unit,0)*factor/100;factor=DexterityBonus(item);if(factor)bonus+=UnitStat(unit,2)*factor/100;damage=UnitStat(item,111);}
 else bonus+=UnitStat(unit,0);
 if(Blue(unit))*color=3;if(Red(unit))*color=1;
 if(bonus<=-90)bonus=-90;
 *minimum=(minPercent+bonus+100)* *minimum/100+damage+add;
 *maximum=(maxPercent+bonus+100)* *maximum/100+damage+add;
}

```
