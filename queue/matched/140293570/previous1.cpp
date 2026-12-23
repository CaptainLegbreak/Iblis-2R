
// 0x140292D60's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140292D60 { namespace {
// Sums a per-level bonus over level bands: levels 2-8 use pValues[0], 9-16 pValues[1], 17-22 pValues[2],
// 23-28 pValues[3], and 29 and up pValues[4].
// 0x0000000140292D60
__declspec(noinline) int sub_0000000140292D60(int nLevel, int* pValues)
{
    if (nLevel <= 1 || !pValues)
        return 0;

    if (nLevel > 28)
        return 7 * pValues[0] + 8 * pValues[1] + 6 * pValues[2] + 6 * pValues[3] + (nLevel - 28) * pValues[4];

    if (nLevel > 22)
        return 7 * pValues[0] + 8 * pValues[1] + 6 * pValues[2] + (nLevel - 22) * pValues[3];

    if (nLevel > 16)
        return 7 * pValues[0] + 8 * pValues[1] + (nLevel - 16) * pValues[2];

    if (nLevel > 8)
        return 7 * pValues[0] + (nLevel - 8) * pValues[1];

    return (nLevel - 1) * pValues[0];
}
} }
struct D2UnitStrc;
struct Record_1401B7560{char gap0[0x24C];unsigned char shift;char gap24D[0x37];unsigned char element;char gap285[3];unsigned minimum,maximum;int minLevels[5],maxLevels[5],symmetry;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
__forceinline int call_140292D60(int a0, int* a1) { return (int)callee_140292D60::sub_0000000140292D60(a0, a1); }
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
int sub_00000001402933C0(D2UnitStrc*,int); // 0x1402933C0
// iblis: differs the same function, seen through the types this unit names
// Modern extracted masteryPERCENT API, actual twoinputs independentlyproven ownbranch +complete28DCD0 case77; classicCalculateMasteryBonus appliedRatio internally, this caller appliesitlocally. No body/clobber claim or inventedthirdinput.
inline int Ratio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}
// FullprimaryCommonSkills1878 +parent28DCD0 unaffected17/38 cases proves actualfiveinputs. Unsigned actual dwEMin record field and sourceoriginal ToHitShift operation retained; actuallevelbonus snapshot precedesaddition. Verified293A70 ratio usesdefinedlow32 products. All actual APIinputs retained.
// 0x140293570
int sub_0000000140293570(unsigned char version,D2UnitStrc*u,int skill,int level,int mastery){auto row=sub_000000014006CD90(version,skill);if(!row)return 0;if(level<=0)return 0;int damage=call_140292D60(level,row->minLevels);damage=(int)((unsigned)damage+row->minimum);damage=(int)((unsigned)damage<<row->shift);if(row->symmetry!=-1&&(damage>256||row->minLevels[0])){int bonus=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->symmetry,skill,level);if(bonus)damage+=Ratio(damage,bonus,100);}if(mastery&&u)damage+=Ratio(damage,sub_00000001402933C0(u,row->element),100);return damage;}



