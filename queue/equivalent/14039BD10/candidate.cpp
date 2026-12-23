#include "D2Assert.h"


// A parameter passed as a small class (non-original names).
template<class T>
struct ByValue
{
    T n;

    __forceinline ByValue(T x) : n(x) {}
};
struct Held
{
    int v;
};
struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x20[0xB10];
    unsigned int aStateBits[8];             // 0xB30
};
union D2SeedStrc
{
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
    unsigned long long lSeed;
};
inline unsigned long long SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    char unk0x10[0x18];
    D2SeedStrc tSeed;                       // 0x28
    char unk0x30[0x58];
    D2StatListExStrc* stats;                // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0[0x2D0];
    int nFlagCount;                         // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            if (nState >= 0 && nState < DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nFlagCount)
            {
                D2StatListExStrc* stats = pUnit->stats;
                if (stats && stats->dwFlags < 0)
                    return (stats->aStateBits[nState / 32] & (1u << (nState % 32))) != 0;
            }
            break;
        }
    }
    return 0;
}

struct Unit;
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, bool bCheckHostile);   // 0x0000000140379B10
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
int sub_00000001402837E0(Unit* unit);   // 0x00000001402837E0
int UNITS_GetBlockRate(D2UnitStrc* pUnit, int bExpansion);   // 0x0000000140282440
int SUNITDMG_IsHitSuccessful(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, int bMissile);   // 0x000000014039B7E0
int SUNITDMG_ApplyDodge(D2GameStrc* pGame, D2UnitStrc* pDefender, int bMissile);   // 0x000000014039C240

inline int SUNITDMG_ApplyBlockOrDodge(D2GameStrc* pGame, D2UnitStrc* pDefender)
{
    Held tChance;
    tChance.v = UNITS_GetBlockRate(pDefender, pGame->nItemsTxtVersion != 1);
    int& nBlockChance = tChance.v;
    if (nBlockChance > 0)
    {
        if (pDefender->dwUnitType == 0 && sub_00000001402837E0(reinterpret_cast<Unit*>(pDefender)) && pDefender->mode != 2)
            nBlockChance /= 3;
        if ((int)((unsigned int)SEED_Roll(&pDefender->tSeed) % 100) < nBlockChance)
            return 1;
    }
    return SUNITDMG_ApplyDodge(pGame, pDefender, 0);
}

inline bool Fights(const D2UnitStrc& t)
{
    const int n = t.dwUnitType;
    if (n == 0)
        return true;
    return n == 1;
}

// What comes of an attack: bit 0 set when it hits, and which way it was avoided.
// 0x000000014039BD10
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, ByValue<D2UnitStrc*> pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset)
{
    unsigned short nFlags = 0;
    if (!pAttacker || !pDefender.n)
        return 0;
    if (!Fights(*pAttacker) || !Fights(*pDefender.n))
        return 0;
    if (!sub_0000000140379B10(pGame, pAttacker, pDefender.n, true))
        return 0;
    if (pDefender.n->dwUnitType == 0 && pDefender.n->mode == 3)
        nFlags = 1;
    if (!sub_0000000140283680(pAttacker, pDefender.n, (pAttacker->dwUnitType == 1 ? 3 : 1) + nRangeOffset, nullptr))
        return 0;
    if (!(nFlags & 1))
    {
        if (SUNITDMG_IsHitSuccessful(pAttacker, pDefender.n, nStatValue, 0) || bAlwaysHit)
            nFlags |= 1;
    }
    if ((nFlags & 1) && !bAlwaysHit)
    {
        Held tBlock;
        tBlock.v = SUNITDMG_ApplyBlockOrDodge(pGame, pDefender.n);
        const int nBlock = tBlock.v;
        if (nBlock & 2)
            nFlags |= 0x100;
        if (nBlock & 4)
            nFlags |= 0x80;
        if (nBlock & 0x10)
            nFlags |= 0x8000;
        if (nBlock & 1)
            nFlags |= 0x10;
        if (nBlock)
            nFlags &= 0xFFFE;
    }
    if ((nFlags & 0x10) && !bAlwaysHit)
        nFlags &= 0xFFFE;
    if (nFlags & 1)
    {
        if (!STATES_CheckState(pDefender.n, 54))
            nFlags |= 4;
    }
    return nFlags;
}
