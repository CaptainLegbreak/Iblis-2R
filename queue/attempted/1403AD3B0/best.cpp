// Source/D2Game/Skills/Skills.cpp
// Adapted from Iblis-Codex's SKILLS_ApplyDamageToTarget (1.14d, Source/D2Game/Skills/Skills.cpp).

#include "D2Assert.h"

struct D2DamageStrc;
struct D2DataTables;
struct D2DataTablesSlotStrc;
struct D2GameStrc;
struct D2SeedStrc;
struct D2StatListExStrc;
struct D2UnitStrc;

struct D2DamageStrc
{
    char unk0x00[0x4];
    unsigned short wResultFlags;            // 0x04
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x8];
    unsigned int dwAnimMode;                // 0x0C
    char unk0x10[0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x58];
    D2StatListExStrc* pStatListEx;          // 0x88
    char unk0x90[0x48];
    D2GameStrc* pGame;                      // 0xD8
    char unk0xE0[0xDD];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2DataTables
{
    char unk0x00[0x2D0];
    unsigned long long nStatesTxtRecordCount; // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    char unk0x08[0x8];
};

struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags1C;                          // 0x1C
    char unk0x20[0xB10];
    unsigned int aStateBits[8];             // 0xB30
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403772D0
int SUNITDMG_ApplyDodge(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bAvoid);   // 0x000000014944EF70
int UNITS_GetBlockRate(D2UnitStrc* pUnit, int bExpansion);   // 0x0000000149347DA0
int sub_00000001402837E0(D2UnitStrc* pUnit);   // 0x00000001402837E0
void DEBUG_Stub6(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nChance, int nRand, const char* szText);   // 0x0000000149428070
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
void D2GAME_MONSTER_ApplyCriticalDamage(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x00000001495889E0
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014039A0C0

inline unsigned int SEED_RollPercentage(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6ac690c5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed) % 100;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{

    D2_ASSERT(pUnit);
    if (pUnit)
    {
        return pUnit->dwUnitType;
    }
    return 6;
}

inline unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit)
{

    D2_ASSERT(pUnit);
    return pUnit ? pUnit->dwAnimMode : 0;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{

    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit)
{

    D2_ASSERT(pUnit);
    return pUnit->pGame;
}

inline int SUNITDMG_ApplyBlockOrDodge(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bAvoid, int bBlock)
{
    if (!bBlock)
    {
        return SUNITDMG_ApplyDodge(pAttacker, pDefender, bAvoid);
    }

    int nBlockChance = UNITS_GetBlockRate(pDefender, pGame->nDataSet != 1);
    if (nBlockChance <= 0)
    {
        return SUNITDMG_ApplyDodge(pAttacker, pDefender, bAvoid);
    }

    if (UNITS_GetUnitType(pDefender) == 0 && sub_00000001402837E0(pDefender) && UNITS_GetUnitMode(pDefender) != 2)
    {
        nBlockChance /= 3;
    }

    const int nRand = SEED_RollPercentage(UNITS_GetSeed(pDefender));
    DEBUG_Stub6(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nBlockChance, nRand, "blocks");
    if (nRand >= nBlockChance)
    {
        return SUNITDMG_ApplyDodge(pAttacker, pDefender, bAvoid);
    }

    return 1;
}

inline int sub_000000014029D380(D2UnitStrc* pUnit, int nState)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            unsigned char nVersion = pUnit->nDataSet;
            D2_ASSERT(nVersion >= 1 && nVersion <= 3);
            if (nState >= 0 && nState < static_cast<int>(g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount))
            {
                D2StatListExStrc* pStatListEx = pUnit->pStatListEx;
                if (pStatListEx && pStatListEx->dwFlags1C < 0)
                    return (pStatListEx->aStateBits[nState / 32] & (1u << (nState % 32))) != 0;
            }
            break;
        }
    }
    return 0;
}

// 0x00000001403AD3B0
void SKILLS_ApplyDamageToTarget(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, int nFlags)
{
    if (!pAttacker || !pDefender)
    {
        return;
    }

    if (UNITS_GetUnitType(pAttacker) == 3)
    {
        D2UnitStrc* pOwner = sub_00000001403772D0(pGame, pAttacker);
        if (pOwner)
        {
            pAttacker = pOwner;
        }
    }

    if (!(pDamage->wResultFlags & 1))
    {
        return;
    }

    const int nBlockFlags = SUNITDMG_ApplyBlockOrDodge(pGame, pAttacker, pDefender, 1, 0);
    if (nBlockFlags & 2)
    {
        pDamage->wResultFlags |= 0x100;
    }

    if (nBlockFlags & 4)
    {
        pDamage->wResultFlags |= 0x80;
    }

    if (nBlockFlags & 0x10)
    {
        pDamage->wResultFlags |= 0x8000;
    }

    if (nBlockFlags & 1)
    {
        pDamage->wResultFlags |= 0x10;
    }

    if (nBlockFlags)
    {
        pDamage->wResultFlags &= ~1;
    }

    if (pDamage->wResultFlags & 1 && !sub_000000014029D380(pDefender, 54))
    {
        pDamage->wResultFlags |= 4;
    }

    D2GAME_MONSTER_ApplyCriticalDamage(pAttacker, pDefender, pDamage);

    if (pDamage->wResultFlags & 1)
    {
        SUNITDMG_ExecuteEvents(pGame, pAttacker, pDefender, 1, pDamage);
    }

    SUNITDMG_ExecuteMissileDamage(pGame, pAttacker, pDefender, pDamage);
}
