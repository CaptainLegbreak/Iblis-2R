// 0x0000000140462E40  Source/D2Game/Missiles/MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SetDamageFlags and MISSMODE_SetMissileHitFlags (1.14d, Source/D2Game/MISSILES/
// MissMode.cpp) and D2MOO (MIT): sets a missile hit's result flags (hit, knockback, block and dodge), its hit class
// and crit, then runs the hit as the owner with the missile's cast id. D2R also copies the missile's stat 0x147
// into the damage.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2MissilesTxt
{
    char _unk0x00[0x24];
    unsigned char nMissileFlags[4];                  // +0x24
    char _unk0x28[0xAE];
    unsigned char nKnockBack;                        // +0xD6
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;                         // +0x00
    unsigned short wResultFlags;                     // +0x04
    char _unk0x06[0x12];
    int nTickCount;                                  // +0x18
    char _unk0x1C[0x11C];
    int n138;                                        // +0x138
    char _unk0x13C[0x8];
    int nEffectParam;                                // +0x144
    bool bEffectEnabled;                             // +0x148
};

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int SUNITDMG_ApplyBlockOrDodge(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, int bPhysical);   // 0x000000014044B930
int MISSILE_GetHitClass(D2UnitStrc* pItem);   // 0x00000001403BB260
void D2GAME_MONSTER_ApplyCriticalDamage(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x00000001405889E0
int MISSILE_GetDataField1C(D2UnitStrc* pMissile);   // 0x00000001403BB080
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000143E2B652_Unknown(D2UnitStrc* pUnit, int nCastId);
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x000000014044CE80
int sub_0000000140436FE0(void* pArg0, void* pArg1, void* pArg2, void* pArg3);   // 0x0000000140436FE0
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014044A9B0

inline unsigned int SEED_RollRandomNumberInline(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

static __forceinline void MISSMODE_SetMissileHitFlags(D2UnitStrc* pMissile, D2DamageStrc* pDamage)
{
    if (MISSILE_GetDataField1C(pMissile) & 1)
    {
        pDamage->dwHitFlags |= 0x20;
    }

    if (MISSILE_GetDataField1C(pMissile) & 2)
    {
        pDamage->dwHitFlags |= 0x80;
    }
}

// 0x0000000140462E40
void MISSMODE_SetDamageFlags(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pDefender, D2DamageStrc* pDamage)
{
#line 6495 "D2Game\\src\\Missiles\\MissMode.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == 3);
    if (!pMissile || UNITS_GetUnitType(pMissile) != 3)
    {
        return;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return;
    }

    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, "D2Game\\src\\Missiles\\MissMode.cpp", 6505));
    if (!pMissilesTxtRecord)
    {
#line 6506 "D2Game\\src\\Missiles\\MissMode.cpp"
        D2_ASSERT(pMissilesTxtRecord);
        return;
    }

    pDamage->wResultFlags |= 1;
    if (!STATES_CheckState(pDefender, 54))
    {
        if (pMissilesTxtRecord->nMissileFlags[0] & gdwBitMasks[6])
        {
            pDamage->wResultFlags |= 4;
        }
        else if (pMissilesTxtRecord->nMissileFlags[0] & gdwBitMasks[7])
        {
            pDamage->wResultFlags |= 0x4000;
        }

        if (pMissilesTxtRecord->nKnockBack > 0 && static_cast<int>(SEED_RollRandomNumberInline(UNITS_GetSeed(pMissile)) % 100) < pMissilesTxtRecord->nKnockBack)
        {
            pDamage->wResultFlags |= 8;
        }
    }

    unsigned int nBlockFlags = SUNITDMG_ApplyBlockOrDodge(pGame, pOwner, pDefender, 1, pDamage->nTickCount != 0);
    if ((nBlockFlags & 0x1F) && !(pMissilesTxtRecord->nMissileFlags[0] & static_cast<unsigned char>(gdwBitMasks[6])) && !pMissilesTxtRecord->nKnockBack)
    {
        pDamage->wResultFlags = pDamage->wResultFlags & static_cast<unsigned short>(~1) | 0x4000;
        nBlockFlags &= 0xFFFFFFE0;
    }

    if (nBlockFlags & 8)
    {
        pDamage->wResultFlags |= 0x200;
    }

    if (nBlockFlags & 2)
    {
        pDamage->wResultFlags |= 0x100;
    }

    if (nBlockFlags & 0x11)
    {
        pDamage->wResultFlags |= 0x10;
    }

    if (nBlockFlags)
    {
        pDamage->wResultFlags &= static_cast<unsigned short>(~1);
    }

    pDamage->nEffectParam = pDamage->nEffectParam & 0xF0 | MISSILE_GetHitClass(pMissile);
    if (pDamage->nEffectParam & 0xF0)
    {
        pDamage->bEffectEnabled = true;
    }

    D2GAME_MONSTER_ApplyCriticalDamage(pOwner, pDefender, pDamage);
    MISSMODE_SetMissileHitFlags(pMissile, pDamage);
    pDamage->n138 = STATLIST_UnitGetStatValue(pMissile, 0x147, 0);
    const int nPreviousCastId = GetUnitCastId(pOwner);
    sub_0000000143E2B652_Unknown(pOwner, GetUnitCastId(pMissile));
    if (pDamage->wResultFlags & 1)
    {
        SUNITDMG_ExecuteEvents(pGame, pOwner, pDefender, 1, pDamage);
        sub_0000000140436FE0(pGame, pOwner, pDefender, pDamage);
    }

    SUNITDMG_ExecuteMissileDamage(pGame, pOwner, pDefender, pDamage);
    sub_0000000143E2B652_Unknown(pOwner, nPreviousCastId);
}
