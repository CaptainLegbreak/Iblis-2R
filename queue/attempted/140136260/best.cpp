#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2MonsterDataStrc
{
    char unk0x00[0x48];
    int n48;                                // 0x48
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwMode;                             // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x10];
    D2SeedStrc tSeed;                       // 0x28
    char unk0x30[0x1BD - 0x30];
    unsigned char nVersion;                 // 0x1BD
};

struct MonsterStats
{
    char unk0x00[0xF0];
    unsigned char flags;                    // 0xF0
};

MonsterStats* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
void sub_0000000140134EA0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140134EA0
int GFX_StepAwayFromUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nScale, int nEvent, int nArg);   // 0x0000000140134F70
void sub_0000000140135150(D2UnitStrc* pUnit, unsigned char nSpread, int nEvent, int nValue);   // 0x0000000140135150
void sub_0000000140135370(D2UnitStrc* pUnit);   // 0x0000000140135370

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

inline MonsterStats* GetMonStats(D2UnitStrc* pUnit)
{
    unsigned char nVersion;
    int nClassId;
    if (!pUnit)
    {
        nVersion = 0;
        nClassId = -1;
    }
    else
    {
        nVersion = pUnit->nVersion;
        nClassId = pUnit->dwClassId;
    }
    return sub_000000014006CB50(nVersion, nClassId);
}

inline int HasFlag4(MonsterStats* pStats)
{
    return pStats->flags & 4;
}

inline int UNITS_GetMode(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwMode : 0;
}

inline bool UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return true;
    int nMode = pUnit->dwMode;
    return pUnit->dwUnitType == 1 && (nMode == 0 || nMode == 12);
}

inline int* GetMonsterTimer(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    int* pTimer = nullptr;
    if (D2MonsterDataStrc* pData = pUnit->pMonsterData)
        pTimer = &pData->n48;
    return pTimer;
}

// Moves an idle client monster: some kinds roll whether they stand, go to the target, step away from it or take a step
// in a random direction.
// 0x0000000140136260
void sub_0000000140136260(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (UNITS_IsDead(pUnit) || UNITS_GetMode(pUnit) != 1)
        return;
    MonsterStats* pStats = GetMonStats(pUnit);
    if (pStats && HasFlag4(pStats))
    {
        int nRoll = SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100;
        if (nRoll >= 40)
        {
            if (nRoll < 60)
            {
                if (pTarget)
                {
                    sub_0000000140134EA0(pUnit, pTarget);
                    return;
                }
            }
            else if (nRoll < 80)
            {
                if (pTarget)
                {
                    GFX_StepAwayFromUnit(pUnit, pTarget, 8, 1, 4);
                    return;
                }
            }
            sub_0000000140135150(pUnit, 8, 1, 4);
            return;
        }
    }
    if (int* pTimer = GetMonsterTimer(pUnit))
        *pTimer = 20;
    sub_0000000140135370(pUnit);
}
