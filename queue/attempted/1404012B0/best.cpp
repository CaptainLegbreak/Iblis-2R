// Scales a missile's damage by the percentage its table's formula gives; a negative one counts as none.
#include <math.h>
struct Record_1400DD730
{
    char _unk0x000[0xB4];
    int dwDmgCalc;                          // 0xB4
    char _unk0x0B8[0x1CC - 0xB8];
};
struct D2MissileDataStrc
{
    char _unk0x00[0xE];
    short nSkillLevel;                      // 0x0E
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char _unk0x008[0x8];
    D2MissileDataStrc* pMissileData;        // 0x010
    char _unk0x018[0xD0];
    int nOwnerType;                         // 0x0E8
    int nOwnerId;                           // 0x0EC
    char _unk0x0F0[0x38];
    unsigned int secondaryFlags;            // 0x128
};
struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nVersion;                 // 0x106
};
struct Damage_1404012B0
{
    char _unk0x00[0x18];
    volatile int n18;                              // 0x18
    int n1C;                                // 0x1C
    volatile int n20;                              // 0x20
    volatile int n24;                              // 0x24
    int n28;                                // 0x28
    volatile int n2C;                              // 0x2C
    volatile int n30;                              // 0x30
    volatile int n34;                              // 0x34
    volatile int n38;                              // 0x38
};
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
int MISSILE_EvaluateMissileFormula(unsigned char version, D2UnitStrc* missile, D2UnitStrc* owner, unsigned calc, int id, int level);   // 0x00000001402C1B20
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwClassId : -1;
}
inline int MISSILE_GetLevel(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == 3 && pMissile->pMissileData)
        return pMissile->pMissileData->nSkillLevel;
    return 0;
}
inline D2UnitStrc* GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit && (pUnit->secondaryFlags & 0x400))
        return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
    return nullptr;
}

// 0x00000001404012B0
void sub_00000001404012B0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, Damage_1404012B0* pDamage)
{
    Record_1400DD730* pRecord = sub_00000001400DD730(pGame->nVersion, UNITS_GetClassId(pMissile));
    if (!pRecord)
        return;
    const int nCalc = pRecord->dwDmgCalc;
    if (nCalc == -1)
        return;
    const int nLevel = MISSILE_GetLevel(pMissile);
    const int nMissileId = UNITS_GetClassId(pMissile);
    int nPercent = MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, GetOwner(pGame, pMissile), nCalc, nMissileId, nLevel);
    if (nPercent < 0)
        nPercent = 0;
    const float fScale = (float)(nPercent / 100.0);
    pDamage->n18 = (int)(pDamage->n18 * fScale);
    pDamage->n20 = (int)(pDamage->n20 * fScale);
    pDamage->n24 = (int)(pDamage->n24 * fScale);
    pDamage->n2C = (int)(pDamage->n2C * fScale);
    pDamage->n30 = (int)(pDamage->n30 * fScale);
    pDamage->n34 = (int)(pDamage->n34 * fScale);
    pDamage->n38 = (int)(pDamage->n38 * fScale);
}
