// 0x0000000140454110  Source/D2Game/Missiles/MissMode.cpp
// A missile server damage function D2R added: the poison lasts for the missile's remaining frames when that is at
// least 10 and no longer than the skill's elemental length; otherwise the hit carries no poison.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2DamageStrc
{
    char _unk0x00[0x38];
    int dwPoisDamage;                                // +0x38
    int dwPoisLen;                                   // +0x3C
};

D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
int sub_0000000140337DA0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bUnk);   // 0x0000000140337DA0

// 0x0000000140454110
void sub_0000000140454110(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner || !pUnit)
    {
        pDamage->dwPoisDamage = 0;
        pDamage->dwPoisLen = 0;
        return;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nSkillLevel = sub_00000001403BB470(pMissile);
    const int nLength = sub_00000001403BC0A0(pMissile) - pGame->dwGameFrame;
    if (nLength >= 10 && nLength <= sub_0000000140337DA0(pGame->nDataSet, pOwner, nSkillId, nSkillLevel, 1))
    {
        pDamage->dwPoisLen = nLength;
        return;
    }

    pDamage->dwPoisDamage = 0;
    pDamage->dwPoisLen = 0;
}
