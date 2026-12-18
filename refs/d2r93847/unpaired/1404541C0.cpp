// 0x00000001404541C0  Source/D2Game/Missiles/MissMode.cpp
// A missile server damage function D2R added: against a monster the physical damage grows by the owner's stat 25
// percent, then 0x140453B80 runs.
struct D2GameStrc;
struct D2UnitStrc;

struct D2DamageStrc
{
    unsigned int dwHitFlags;                         // +0x00
    unsigned short wResultFlags;                     // +0x04
    char _unk0x06[0x12];
    int nTickCount;                                  // +0x18
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void sub_0000000140453B80(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x0000000140453B80

// 0x00000001404541C0
void sub_00000001404541C0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
    {
        return;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (pOwner)
    {
        const int nDamage = pDamage->nTickCount;
        pDamage->nTickCount = STATLIST_UnitGetStatValue(pOwner, 25, 0) * nDamage / 100 + nDamage;
    }

    sub_0000000140453B80(pGame, pMissile, pUnit, pDamage);
}
