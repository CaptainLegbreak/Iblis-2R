#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct D2GameStrc;
struct D2AnimSeqStrc;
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
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    char unk0x10[0x18];
    D2SeedStrc tSeed;                       // 0x28
    char unk0x30[0x10];
    D2AnimSeqStrc* pAnimSeq;                // 0x40
    char unk0x48[0x10];
    int n58;                                // 0x58
    char unk0x5C[0x2C];
    StatList* stats;                        // 0x88
    char unk0x90[0x98];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Unit;
struct Unit2D69D0;
struct Unit_14027D6D0;
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
void sub_0000000140293F90(Unit2D69D0*, int*, int*, int*);   // 0x0000000140293F90
void sub_00000001402D6AE0(Unit*, unsigned int, unsigned int, int, void*, int*, unsigned char);   // 0x00000001402D6AE0
int sub_000000014039C0B0(Unit* pUnit);   // 0x000000014039C0B0

__forceinline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}
inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}
__forceinline void COMPOSIT_GetWeaponClassId(D2UnitStrc* pUnit, void* pInventory, int* pWeaponClassId)
{
    if (!pUnit)
        return;
    unsigned int nUnitType = pUnit->dwUnitType;
    unsigned int nClassId = pUnit->dwClassId;
    int& nMode = *pWeaponClassId;
    if (nUnitType <= 1 && pUnit->pAnimSeq)
        nMode = pUnit->n58;
    else
        nMode = pUnit->mode;
    if (pUnit->secondaryFlags & 8)
        sub_0000000140293F90(reinterpret_cast<Unit2D69D0*>(pUnit), reinterpret_cast<int*>(&nUnitType), reinterpret_cast<int*>(&nClassId), &nMode);
    sub_00000001402D6AE0(reinterpret_cast<Unit*>(pUnit), nUnitType, nClassId, nMode, pInventory, pWeaponClassId, pUnit->nItemsTxtVersion);
}
__forceinline int SUNITDMG_RollChance(D2UnitStrc* pUnit, int nChance)
{
    return static_cast<int>(static_cast<unsigned int>(SEED_Roll(UNITS_GetSeed(pUnit))) % 100) < nChance;
}

// Whether the defender gets out of the way of a hit: 8 evades while moving, 16 blocks with claws, 4 dodges, 2 avoids.
// 0x000000014039C240
int SUNITDMG_ApplyDodge(D2GameStrc* pGame, D2UnitStrc* pDefender, int bAvoid)
{
    void* pUnused = pGame;   // read nowhere: the original still stores it
    (void)pUnused;
    int nResult = 0;
    if (pDefender && pDefender->dwUnitType == 0)
    {
        if (pDefender->mode == 3 || pDefender->mode == 2)
        {
            const int nEvade = STATLIST_UnitGetStatValue(pDefender, 340, 0);
            if (nEvade > 0)
            {
                if (SUNITDMG_RollChance(pDefender, nEvade))
                    nResult = 8;
            }
            return nResult;
        }
        const int nWeaponBlock = sub_000000014039C0B0(reinterpret_cast<Unit*>(pDefender));
        if (nWeaponBlock > 0)
        {
            int nWeaponClassId;
            COMPOSIT_GetWeaponClassId(pDefender, sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pDefender)), &nWeaponClassId);
            if (nWeaponClassId == 13)
            {
                if (SUNITDMG_RollChance(pDefender, nWeaponBlock))
                    return 16;
            }
        }
        if (!bAvoid)
        {
            const int nDodge = STATLIST_UnitGetStatValue(pDefender, 338, 0);
            if (nDodge > 0)
            {
                if (SUNITDMG_RollChance(pDefender, nDodge))
                    return 4;
            }
        }
        else
        {
            const int nAvoid = STATLIST_UnitGetStatValue(pDefender, 339, 0);
            if (nAvoid > 0)
            {
                if (SUNITDMG_RollChance(pDefender, nAvoid))
                    return 2;
            }
        }
    }
    else
    {
        const int bMoving = pDefender && (pDefender->mode == 15 || pDefender->mode == 2);
        if (!bMoving)
        {
            const int nWeaponBlock = sub_000000014039C0B0(reinterpret_cast<Unit*>(pDefender));
        if (nWeaponBlock > 0)
        {
            int nWeaponClassId;
            COMPOSIT_GetWeaponClassId(pDefender, sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pDefender)), &nWeaponClassId);
            if (nWeaponClassId == 13)
            {
                if (SUNITDMG_RollChance(pDefender, nWeaponBlock))
                    return 16;
            }
        }
        if (!bAvoid)
        {
            const int nDodge = STATLIST_UnitGetStatValue(pDefender, 338, 0);
            if (nDodge > 0)
            {
                if (SUNITDMG_RollChance(pDefender, nDodge))
                    return 4;
            }
        }
        else
        {
            const int nAvoid = STATLIST_UnitGetStatValue(pDefender, 339, 0);
            if (nAvoid > 0)
            {
                if (SUNITDMG_RollChance(pDefender, nAvoid))
                    return 2;
            }
        }
        }
        else
        {
            const int nEvade = STATLIST_UnitGetStatValue(pDefender, 340, 0);
            if (nEvade > 0)
            {
                if (SUNITDMG_RollChance(pDefender, nEvade))
                    nResult = 8;
            }
            return nResult;
        }
    }
    return 0;
}
