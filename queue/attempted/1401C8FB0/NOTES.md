
## 2r-lanes0406-esk (esk), 2026-12-24 04:52:16Z

# Kick-damage text: complete source negative

Full SkillDesc.cpp3360..3405, GetSkillParamByLevel1045 and DrawDamageRange2392, complete supplied Ratio refs/d2r93847/unpaired/14028D5F0.cpp30..49. Whole current interface/source role proof: added dataset leading slot, Unit/Skill/SkillsTxt/level, extracted String output slot6, originalY int preserved unused slot7, color output slot8. All physical actual inputs retained; no invented carrier or used-slot omission. Known damage, row, progressive and String APIs all remain opaque. No protection/network/loader body work.

Claim terminal0 then separate JSON ownership inspection before source edits. No prior target history/tries. Two initial compilation errors were only an invalid repeated out-of-class member declaration; corrected actual member marker inside class, no flags/tools/settings change.

Three complete source bodies: first1148/native1152 with spilled kick output locals and broadframe; explicit value snapshots1156 restored frameA0 and all GPR sequences; actual scratch lifetime block plus input-ID snapshot before output-color initialization1152/native1152 with ONLY27 stack-home displacement bytes. Native kick scratch offsets30/34/38 vsours34/38/30; native later progressive outputs reuse30/34, ours3C/40. Text/cookie/output-string homes consequently+8. No artificial aggregate/padding/home forces or RA grammar. All actual operational instructions/branches otherwise same in LCS; stock equiv.py REFUSED15/15 instruction comparison, so NO EQUIVALENT or EQUAL claim and no submission. Do not count same length as exact.

Current preferred complete source follows. Future verified whole kick helper might establish a real output non-escape boundary; not assumed here, no private helper visibility or clobber claim.

```cpp
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct D2UnitStrc;struct D2SkillStrc;
struct D2SkillsTxt{short nSkillId;char p2[0x1B6];int dwParam[2];};
struct String_1400357E0{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];
String_1400357E0&assign(const char*,unsigned long long); // 0x00000001400648B0
};
D2SkillsTxt*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
// iblis: differs source-proven actual SkillsTxt partial view; same canonical skill-row lookup.
int SKILLS_GetMinPhysDamage(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014024BF80
int SKILLS_GetMaxPhysDamage(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014024C1C0
int SKILLDESC_SumProgressiveBonus(); // 0x00000001401C0280
void SKILLS_CalculateKickDamage(D2UnitStrc*,int*,int*,int*); // 0x000000014024E800
// iblis: differs equivalent actual Unit view; complete source four-output-pointer kick calculation API.
void SKILLDESC_AddProgressiveDamage(D2UnitStrc*,int*,int*,int*); // 0x00000001401C04A0
void sub_00000001401C0B90(char*,int,int); // 0x00000001401C0B90
inline int SkillParam(unsigned char version,int id,int level){auto row=sub_0000000140067390(version,id);if(!row)return 0;if(level<=0)return 0;return row->dwParam[0]+(level-1)*row->dwParam[1];}
// Complete supplied modern helper refs/d2r93847/unpaired/14028D5F0.cpp30..49.
inline int Ratio(int value,int multiplier,int divisor){
 if(!divisor)return 0;
 if(value>0x100000){if((value>>4)<divisor)return static_cast<int>(multiplier*static_cast<long long>(value)/divisor);return static_cast<int>(static_cast<unsigned>(multiplier)*static_cast<unsigned>(value/divisor));}
 if(multiplier>0x10000){if((multiplier>>4)<divisor)return static_cast<int>(multiplier*static_cast<long long>(value)/divisor);return static_cast<int>(static_cast<unsigned>(value)*static_cast<unsigned>(multiplier/divisor));}
 return static_cast<int>(static_cast<unsigned>(multiplier)*static_cast<unsigned>(value))/divisor;
}
inline void DamageText(String_1400357E0*out,int minimum,int maximum){if(minimum>=maximum)maximum=minimum+1;char text[32];sub_00000001401C0B90(text,minimum,maximum);out->assign(text,*text?strlen(text):0);}
// Full primary SkillDesc.cpp3360..3405 + GetSkillParamByLevel1045 and DrawDamageRange2392.
// Labelled modern extracted formatting interface: added leading dataset; original left/right UI positions
// become String* output and int* color, with the original Y int formal preserved unused in slot7.
// Non-original explicit output-value snapshot boundary: kick output scratch addresses are no longer
// used after the complete source-known kick calculation. Later progressive output uses separate locals.
// Pure local ratios are evaluated before the opaque kick call as current target does; all captured
// operands are unchanged and the kick routine receives only the independently initialized locals.
// 0x00000001401C8FB0
void SKILLDESC_DrawKickDamage(unsigned char version,D2UnitStrc*unit,D2SkillStrc*skill,D2SkillsTxt*record,int level,String_1400357E0*out,int originalY,int*color){
 if(!skill)return;if(!record)return;
 const int id=record->nSkillId;*color=0;
 int minimum=SKILLS_GetMinPhysDamage(version,unit,id,level,1)>>8;
 int maximum=SKILLS_GetMaxPhysDamage(version,unit,id,level,1)>>8;
 int bonus=SKILLDESC_SumProgressiveBonus();bonus+=SkillParam(version,id,level);if(bonus)*color=3;
 minimum+=Ratio(minimum,bonus,100);maximum+=Ratio(maximum,bonus,100);
 int kickMinimum,kickMaximum;
 {int kickMin=0,kickMax=0,percent=bonus;SKILLS_CalculateKickDamage(unit,&kickMin,&kickMax,&percent);
 kickMinimum=kickMin+Ratio(kickMin,percent,100);kickMaximum=kickMax+Ratio(kickMax,percent,100);}
 int elemMin=0,elemMax=0;SKILLDESC_AddProgressiveDamage(unit,&elemMin,&elemMax,color);
 const int resultMin=kickMinimum+minimum+elemMin;const int resultMax=kickMaximum+maximum+elemMax;
 DamageText(out,resultMin,resultMax);
}


```
