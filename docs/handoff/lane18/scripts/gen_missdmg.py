import sys
va, name, base, lev, calc, desc = sys.argv[1:7]
src = '''// %(desc)s
// D2Common Missile.cpp (D2MOO %(name)s): the missile's level and id default from the missile unit; base
// damage plus the per-level bonus, raised by the damage formula's percentage, shifted by HitShift.
typedef unsigned char uint8_t;

#pragma pack(push, 4)
struct Record_1400DD730
{
    char _unk0x000[0xD8];
    int dwMinDamage;                                 // +0xD8
    int dwMaxDamage;                                 // +0xDC
    int dwMinLevDam[5];                              // +0xE0
    int dwMaxLevDam[5];                              // +0xF4
    int dwDmgCalc1;                                  // +0x108
    char _unk0x10C[0x4];
    int dwEMin;                                      // +0x110
    int dwEMax;                                      // +0x114
    int dwMinELev[5];                                // +0x118
    int dwMaxELev[5];                                // +0x12C
    int dwEDmgCalc1;                                 // +0x140
    char _unk0x144[0x1B8 - 0x144];
    uint8_t nHitShift;                               // +0x1B8
    char _unk0x1B9[0x1CC - 0x1B9];
};
#pragma pack(pop)

struct D2MissileDataStrc
{
    char _unk0x00[0xE];
    short nSkillLevel;                               // +0x0E
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    char _unk0x08[0x8];
    D2MissileDataStrc* pMissileData;                 // +0x10
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

Record_1400DD730* sub_00000001400DD730(uint8_t nVersion, int nId);   // 0x00000001400DD730
int sub_0000000140292D60(int nLevel, int* pValues);   // 0x0000000140292D60
int MISSILE_EvaluateMissileFormula(unsigned char version, D2UnitStrc* missile, D2UnitStrc* owner, unsigned calc, int id, int level);   // 0x00000001402C1B20

inline int MISSILE_GetLevel(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
        return pMissile->pMissileData->nSkillLevel;
    return 0;
}

// Actual D2MOO DATATBLS_ApplyRatio body inlined at native call site; unsigned32 products retain native wrap before signed division.
inline int ApplyRatio_293A70(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}

// 0x%(va)s
int %(name)s(uint8_t nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel)
{
    if (pMissile && pMissile->dwUnitType != UNIT_MISSILE)
        return 0;

    if (nMissileId < 0 && pMissile)
        nMissileId = pMissile->dwClassId;

    if (nLevel <= 0 && pMissile)
        nLevel = MISSILE_GetLevel(pMissile);

    Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(nVersion, nMissileId);
    if (!pMissilesTxtRecord)
        return 0;

    int nDamage = pMissilesTxtRecord->%(base)s + sub_0000000140292D60(nLevel, pMissilesTxtRecord->%(lev)s);
    if (pMissilesTxtRecord->%(calc)s != -1)
    {
        int nPercent = MISSILE_EvaluateMissileFormula(nVersion, pMissile, pOwner, pMissilesTxtRecord->%(calc)s, nMissileId, nLevel);
        if (nPercent)
            nDamage += ApplyRatio_293A70(nDamage, nPercent, 100);
    }
    return nDamage << pMissilesTxtRecord->nHitShift;
}
''' % dict(va='0000000'+va if len(va)==9 else va, name=name, base=base, lev=lev, calc=calc, desc=desc)
open('/home/claude/iblis-2r/work/%s/candidate.cpp' % va, 'w').write(src)
