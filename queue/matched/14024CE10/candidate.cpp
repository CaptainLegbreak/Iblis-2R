// Maximum elemental damage of one of a skill's three missiles (index 0 to 2), at the given skill level, raised by the
// owner's mastery of the missile's element and shifted down by 8.
#include "D2Assert.h"
typedef unsigned char uint8_t;
struct Record_14006E6C0 { char aUnk00[0x12C]; };
struct SkillMissiles_14024CE10
{
    char _unk0x00[0x38];
    short wMissile[3];                               // +0x38
};
Record_14006E6C0* sub_000000014006E6C0(unsigned char nType, int nId);   // 0x000000014006E6C0
#pragma pack(push, 4)
struct Record_1400C5F30
{
    char _unk0x000[0x10C];
    uint8_t nElemType;                               // +0x10C
    char _unk0x10D[0x1CC - 0x10D];
};
#pragma pack(pop)
Record_1400C5F30* sub_00000001400C5F30(uint8_t nVersion, int nId);   // 0x00000001400C5F30
struct D2UnitStrc;
int MISSILE_GetMaxElemDamage(uint8_t nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel);   // 0x0000000140293CF0
int MasteryPercent(D2UnitStrc* pUnit, uint8_t nElemType);   // 0x000000014024C400
struct Tables{char a[0x1128];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
// Actual D2MOO DATATBLS_ApplyRatio body inlined at native call site; unsigned32 products retain native wrap before signed division.
inline int ApplyRatio_293A70(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}

// 0x000000014024CE10
int sub_000000014024CE10(uint8_t nVersion, D2UnitStrc* pUnit, int nSkillId, int nLevel, int nIndex)
{
    if (nLevel <= 0 || nIndex < 0 || nIndex > 2)
        return 0;
    const SkillMissiles_14024CE10* pSkill = reinterpret_cast<const SkillMissiles_14024CE10*>(sub_000000014006E6C0(nVersion, nSkillId));
    if (!pSkill)
        return 0;
    int nMissile = pSkill->wMissile[nIndex];
    if (nMissile < 0 || nMissile >= GetTables(nVersion)->missileCount)
        return 0;
    Record_1400C5F30* pMissileTxt = sub_00000001400C5F30(nVersion, nMissile);
    if (!pMissileTxt)
        return 0;
    int nDamage = MISSILE_GetMaxElemDamage(nVersion, nullptr, pUnit, nMissile, nLevel);
    if (pUnit)
    {
        int nMastery = MasteryPercent(pUnit, pMissileTxt->nElemType);
        nDamage += ApplyRatio_293A70(nDamage, nMastery, 100);
    }
    return nDamage >> 8;
}
