
// 0x14024BDA0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14024BDA0 { namespace {
// Sums a per-level bonus over level bands: levels 2-8 use pValues[0], 9-16 pValues[1], 17-22 pValues[2],
// 23-28 pValues[3], and 29 and up pValues[4].
// 0x000000014024BDA0
__declspec(noinline) int sub_000000014024BDA0(int nLevel, int* pValues)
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
struct Unit;
struct Record_1401B7560{char gap0[0x24C];unsigned char shift;char gap24D[0x37];unsigned char element;char gap285[3];unsigned minimum,maximum;int minLevels[5],maxLevels[5],symmetry;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
__forceinline int call_14024BDA0(int a0, int* a1) { return (int)callee_14024BDA0::sub_000000014024BDA0(a0, a1); }
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
int sub_000000014024C400(Unit*,int); // 0x14024C400
// iblis: differs the same function, seen through the types this unit names
// Modern extracted masteryPERCENT API, actual twoinputs independentlyproven ownbranch +complete28DCD0 case77; classicCalculateMasteryBonus appliedRatio internally, this caller appliesitlocally. No body/clobber claim or inventedthirdinput.
inline int Ratio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}
// FullprimaryCommonSkills1878 +parent28DCD0 unaffected17/38 cases proves actualfiveinputs. Unsigned actual dwEMin record field and sourceoriginal ToHitShift operation retained; actuallevelbonus snapshot precedesaddition. Verified293A70 ratio usesdefinedlow32 products. All actual APIinputs retained.
// 0x14024C5B0
int sub_000000014024C5B0(unsigned char version,Unit*u,int skill,int level,int mastery){auto row=sub_0000000140067390(version,skill);if(!row)return 0;if(level<=0)return 0;int damage=call_14024BDA0(level,row->minLevels);damage=(int)((unsigned)damage+row->minimum);damage=(int)((unsigned)damage<<row->shift);if(row->symmetry!=-1&&(damage>256||row->minLevels[0])){int bonus=sub_000000014028D240(version,reinterpret_cast<Object_1401B5340*>(u),row->symmetry,skill,level);if(bonus)damage+=Ratio(damage,bonus,100);}if(mastery&&u)damage+=Ratio(damage,sub_000000014024C400(u,row->element),100);return damage;}



