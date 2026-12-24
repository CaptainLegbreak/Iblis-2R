
## 2r-lanes0406-esk (esk), 2026-12-24 05:02:21Z

# Weapon-stat formatter: complete source negative

Complete primary SkillDesc.cpp2897..2975, Items.cpp1921/1938/7299, StatsEx.cpp1221, supplied modern Ratio1402465C0.cpp30..49 and source DrawDamageRange. Whole current source role/dependency/safety audit before claim; target fresh with no prior history/tries. Claim terminal0 and separate ownJSON inspected before source writes/compile.

Eight real source positions retained: added dataset, Unit,Skill,SkillsTxt,level,extracted String output,originalY genuinely unused,color output. Actual source-defined initialized damage scalars and every known opaque helper input preserved. Current source scaling order version delta explicitly labelled: add skill elemental damage then sourceDamage scaling. State78 ordinary extended-stat flags projection atB38 is only a partial actual view, not guessed complete class/padding. Single actual dataset retail assert retained, no classic-only invented assertions.

FIRST complete body is1854normalized/native1861 broad negative. Raw stock diagnostic misreads cookie relocation at earlier changed prologue offset; no image/tool/normalizer workaround. Actual whole owned-body instruction comparison necessary for any future source reasoning; no false one-byte claim. No second RA/loop/clamp spelling probes. GetElementalDamage203580 and AddElementalStatDamage205E40 stay opaque with full canonical seven/four input interfaces. No unsafe historical pointer-punning implementation copied from older203580 source, no helper parity/clobber claim.

Only ordinary stat/record/inventory/mastery/text roles; no protected/network/loader body work. Full preferred source preserved below.

```cpp
#include "D2Assert.h"
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct Inventory;struct ItemData;
struct StatList{char p0[0x1C];int flags;char p20[0xB10];unsigned stateFlagsFirst3[3];};
struct Unit{int type,classId,id,mode;ItemData*data;char p18[0x70];StatList*stats;Inventory*inventory;char p98[0x125];unsigned char version;};
struct Skill;
struct SkillDesc{short nSkillId;char p2[0x24B];unsigned char srcDam;char p24E[0x36];unsigned char element;};
struct ItemRow{char p0[0x116];short strength,dexterity;};
struct StatRecord;struct Tables{char p0[0x2D0];int stateCount;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
struct String_1400357E0{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];
String_1400357E0&assign(const char*,unsigned long long); // 0x00000001400648B0
};
StatRecord*StatRow(unsigned char,int); // 0x00000001400DD5D0
// iblis: differs equivalent actual StatCost view.
int Total(StatList*,int,StatRecord*); // 0x000000014020BB70
// iblis: differs source-proven StatList projection; canonical full API retained.
ItemRow*GetItemRow(unsigned char,int); // 0x0000000140214DE0
// iblis: differs equivalent actual base-item row projection.
Inventory*sub_0000000140236970(Unit*); // 0x0000000140236970
Unit*sub_000000014023FBB0(Inventory*); // 0x000000014023FBB0
int sub_0000000140228C10(Unit*); // 0x0000000140228C10
int SKILLS_GetWeaponMasteryBonus(Unit*,Unit*,Skill*,int); // 0x000000014024D610
// iblis: differs equivalent Unit/Skill aliases, all four source slots unchanged.
void sub_00000001401C3060(Unit*,int*,int*,unsigned char); // 0x00000001401C3060
// iblis: differs complete source-identified AddElementalStatDamage role; canonical four actual inputs preserved, opaque body.
void sub_00000001401C07A0(unsigned char,Unit*,SkillDesc*,int,int*,int*,int*); // 0x00000001401C07A0
// iblis: differs equivalent full source skill-row projection, all seven canonical inputs unchanged; no historical pointer-punning implementation copied.
void sub_00000001401C0B90(char*,int,int); // 0x00000001401C0B90
inline Tables*GetTables(unsigned char v){D2_ASSERT((unsigned char)(v-1)<=2);return g_aDataTables[v].tables;}
inline int UnitStat(Unit*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto row=StatRow(u->version,stat);if(!row)return 0;return Total(list,stat<<16,row);}
inline short StrengthBonus(Unit*u){if(u&&u->type==4){auto row=GetItemRow(u->version,u->classId);if(row&&row->strength!=1)return row->strength;}return 100;}
inline short DexBonus(Unit*u){if(u&&u->type==4){auto row=GetItemRow(u->version,u->classId);if(row&&row->dexterity!=1)return row->dexterity;}return 100;}
// Full primary Items.cpp7299 and StatsEx.cpp1221, constant state78. Partial actual StateFlags projection,
// not a claim about the complete StatListEx size or any other field beyond these used bytes.
inline bool ThrowingMastery(Unit*u){if(u){switch(u->type){case 0:case 1:case 3:if(78<GetTables(u->version)->stateCount){auto list=u->stats;if(list&&list->flags<0)return (list->stateFlagsFirst3[2]&0x4000)!=0;}break;}}return false;}
// Full supplied modern Ratio helper refs/d2r93847/unpaired/14028D5F0.cpp30..49.
inline int Ratio(int v,int m,int d){if(!d)return 0;if(v>0x100000){if((v>>4)<d)return static_cast<int>(m*static_cast<long long>(v)/d);return static_cast<int>(static_cast<unsigned>(m)*static_cast<unsigned>(v/d));}if(m>0x10000){if((m>>4)<d)return static_cast<int>(m*static_cast<long long>(v)/d);return static_cast<int>(static_cast<unsigned>(v)*static_cast<unsigned>(m/d));}return static_cast<int>(static_cast<unsigned>(m)*static_cast<unsigned>(v))/d;}
inline void DamageText(String_1400357E0*out,int min,int max){if(min>=max)max=min+1;char text[32];sub_00000001401C0B90(text,min,max);out->assign(text,*text?strlen(text):0);}
// Full primary SkillDesc.cpp2897..2975, Items.cpp1921/1938/7299 and StatsEx.cpp1221.
// Actual extracted formatting interface mirrors the independently audited Kick formatter: added dataset,
// output String/color replace original left/right slots; original Y stays genuinely unused in slot7.
// Labelled modern version delta: sourceDamage scaling applies AFTER skill elemental damage is added.
// All real helpers remain opaque; no protected, networking or loader implementations included.
// 0x00000001401C5BE0
void SKILLDESC_DrawWeaponStatDamage(unsigned char version,Unit*unit,Skill*skill,SkillDesc*record,int level,String_1400357E0*out,int originalY,int*color){
 if(!skill||!record)return;*color=0;auto inventory=sub_0000000140236970(unit);if(!inventory)return;
 Unit*item=sub_000000014023FBB0(inventory);if(!item||!sub_0000000140228C10(item))return;
 int bonus=0;int factor=StrengthBonus(item);if(factor)bonus=UnitStat(unit,0)*factor/100;factor=DexBonus(item);if(factor)bonus+=UnitStat(unit,2)*factor/100;
 int minimum=UnitStat(unit,159),maximum=UnitStat(unit,160);bonus+=UnitStat(unit,25);
 const int minPercent=UnitStat(unit,18),maxPercent=UnitStat(unit,17);if(bonus<=-90)bonus=-90;
 minimum+=(minPercent+bonus)*minimum/100;maximum+=(maxPercent+bonus)*maximum/100;
 int mastery=0;if(ThrowingMastery(unit))mastery=SKILLS_GetWeaponMasteryBonus(unit,item,skill,1);
 minimum+=Ratio(minimum,mastery,100);maximum+=Ratio(maximum,mastery,100);
 sub_00000001401C3060(unit,&minimum,&maximum,record->element);if(maximum<minimum)maximum=minimum;
 sub_00000001401C07A0(version,unit,record,level,&minimum,&maximum,color);
 const int sourceDamage=record->srcDam;int scaledMin=Ratio(minimum,sourceDamage,128),scaledMax=Ratio(maximum,sourceDamage,128);
 DamageText(out,scaledMin,scaledMax);
}

```

## 2r-mkh0 (esk), 2026-12-24 05:20:18Z

# Fresh-owner complete exact-helper visibility hypothesis: negative
Full primary SkillDesc2897..2975 and earlier0406 one-body history read in full; no own attempt. Actual parent full1861 flow/known API audit retained all eight source slots, real initialized damage and string outputs, one assert. Newly official205E40 source was not available in previous parent attempt. Appended COMPLETE unchanged newly exact helper (shared actual UnitStat/Unit offsets) with its own marker; no invented purity/clobbers/noalias/ABI omissions.
ONE substantive fresh-owner compile: private205E40 independently BYTE EQUAL1064B/all12unwind and all switch/data/code fragments EQUAL in this TU. Parent STILL1854 normalized/native1861, same rawcookie offset diagnostic from prior changed prologue. Thus truthful new helper visibility is INERT, not an unblock. No tool/image/checker alteration, no false EQUAL/equivalence. Full source and stocktries archived; no RA/loop/layout repeats. All opaque203580 seven inputs preserved; no unsafe historical pointer-punning body included. No protected/network/loader bodywork.
