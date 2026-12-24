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
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) void SKILLS_CalculateKickDamage(D2UnitStrc*,int*,int*,int*); // 0x000000014024E800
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

