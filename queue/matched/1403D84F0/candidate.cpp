struct MonsterData_1403D84F0
{
    char pad000[0x18];
    short nSeed;                            // 0x18
};
struct Seed_1403D84F0
{
    unsigned int nLow;
    unsigned int nHigh;
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad004[0x10 - 0x04];
    MonsterData_1403D84F0* pMonsterData;         // 0x10
    char pad018[0x28 - 0x18];
    Seed_1403D84F0 tSeed;                        // 0x28
};
inline unsigned int Roll_1403D84F0(Seed_1403D84F0* pSeed)
{
    unsigned long long o_nNext = pSeed->nLow * 0x6AC690C5ull + pSeed->nHigh;
    unsigned long long& nNext = o_nNext;
    pSeed->nLow = static_cast<unsigned int>(nNext);
    pSeed->nHigh = static_cast<unsigned int>(nNext >> 32);
    return static_cast<unsigned int>(nNext);
}

// Gives the monster a new name seed.
// 0x00000001403D84F0
void sub_00000001403D84F0(D2UnitStrc* pUnit, void* pUnused, int bRoll)
{
    if (!pUnit || !bRoll)
        return;
    const unsigned int nSeed = Roll_1403D84F0(&pUnit->tSeed);
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->nSeed = static_cast<short>(nSeed);
}
