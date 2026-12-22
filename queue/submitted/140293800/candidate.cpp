// iblis: std:c++17
// Fullprimary Common/SKILLS/Skills.cpp1920 GetMaxElemDamage, exactowned28DCD0 cases18/39/50/53 prove5moderninputs(version,unit,skill,level,mastery).
struct D2UnitStrc;struct Object_1402019A0;
struct Record_1401B7560{char gap[0x24C];unsigned char shift,sourceDamage;char gap24E[0x36];unsigned char element;char gap285[7];int maximum;char gap290[0x14];int maxLevel[5];int synergy;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
int sub_0000000140292D60(int,int*); // 0x140292D60
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
int MasteryPercent(D2UnitStrc*,int); // 0x1402933C0
// iblis: differs the same object under the type this unit uses
// Modern mastery-percent two-input role independentlyseenin completeknownSpecialParam case77 and here; APIopaque unchanged, no thirdargumentinvented.
// Complete verified293A70 inline DATATBLS_ApplyRatio source; DWORDwrapped products before signeddivision preserved.
inline int ApplyRatio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return int((long long)multiplier*value/divisor);return int(unsigned(multiplier)*unsigned(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return int((long long)multiplier*value/divisor);return int(unsigned(value)*unsigned(multiplier/divisor));}return int(unsigned(multiplier)*unsigned(value))/divisor;}
// Non-original semantic calculation boundary groups the source base/level-bonus/shift expression without changing field accesses or call ordering.
inline int DamageBase(Record_1401B7560*row,int level){return (row->maximum+sub_0000000140292D60(level,row->maxLevel))<<row->shift;}
// 0x140293800
int SKILLS_GetMaxElemDamage(unsigned char version,D2UnitStrc*u,int skill,int level,int applyMastery){auto row=sub_000000014006CD90(version,skill);if(!row)return 0;if(level<=0)return 0;int damage=DamageBase(row,level);if(row->synergy!=-1){int bonus=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->synergy,skill,level);if(bonus)damage+=ApplyRatio(damage,bonus,100);}if(applyMastery&&u){int bonus=MasteryPercent(u,row->element);damage+=ApplyRatio(damage,bonus,100);}return damage;}
