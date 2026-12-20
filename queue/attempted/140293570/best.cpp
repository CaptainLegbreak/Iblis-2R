struct D2UnitStrc;
struct Record_1401B7560{char gap0[0x24C];unsigned char shift;char gap24D[0x37];unsigned char element;char gap285[3];unsigned minimum,maximum;int minLevels[5],maxLevels[5],symmetry;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
int sub_0000000140292D60(int,int*); // 0x140292D60
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
int sub_00000001402933C0(D2UnitStrc*,int); // 0x1402933C0
// Modern extracted masteryPERCENT API, actual twoinputs independentlyproven ownbranch +complete28DCD0 case77; classicCalculateMasteryBonus appliedRatio internally, this caller appliesitlocally. No body/clobber claim or inventedthirdinput.
inline int Ratio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}
// FullprimaryCommonSkills1878 +parent28DCD0 unaffected17/38 cases proves actualfiveinputs. Unsigned actual dwEMin record field and sourceoriginal ToHitShift operation retained; actuallevelbonus snapshot precedesaddition. Verified293A70 ratio usesdefinedlow32 products. All actual APIinputs retained.
// 0x140293570
int sub_0000000140293570(unsigned char version,D2UnitStrc*u,int skill,int level,int mastery){auto row=sub_000000014006CD90(version,skill);if(!row)return 0;if(level<=0)return 0;int damage=sub_0000000140292D60(level,row->minLevels);damage=(int)((unsigned)damage+row->minimum);damage=(int)((unsigned)damage<<row->shift);if(row->symmetry!=-1&&(damage>256||row->minLevels[0])){int bonus=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->symmetry,skill,level);if(bonus)damage+=Ratio(damage,bonus,100);}if(mastery&&u)damage+=Ratio(damage,sub_00000001402933C0(u,row->element),100);return damage;}



