// Adapted from Iblis-Codex MISSILE_RollPierce (1.14d, Source/D2Client/UNIT/Missile.cpp) and D2MOO (MIT). D2R adds a
// player's skill pierce bonus (0x14033DEB0) and rolls up to four pierces with a continue flag.
struct D2UnitStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2MissilesTxt
{
    char _unk0x00[0x24];
    unsigned char nMissileFlags[4];                  // +0x24
};

extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140166040
// iblis: differs the caller zero-extends the data-set byte at the call (movzx ecx, bl)
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
int sub_000000014033DEB0(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg3, int nArg4, void* pArg5);   // 0x000000014033DEB0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2UnitStrc* sub_000000014034B000(D2UnitStrc* pUnit);   // 0x000000014034B000
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_0000000140367110(D2SeedStrc* pSeed, int nSeed);   // 0x0000000140367110
int MISSILE_GetClassId(D2UnitStrc* pMissile);   // 0x00000001403BAEF0

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

// 0x00000001401BCED0
void MISSILE_RollPierce(D2UnitStrc* pMissile, D2UnitStrc* pOwner)
{
    int bContinue = 1;
    int nPierce = 0;
    if (pOwner && UNITS_GetUnitType(pOwner) != 0 && UNITS_GetUnitType(pOwner) != 1)
    {
        return;
    }

    const unsigned char nDataFlag = UNITS_GetDataSet(pMissile);
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nDataFlag, MISSILE_GetClassId(pMissile));
    if (!(pMissilesTxtRecord->nMissileFlags[2 >> 3] & gdwBitMasks[2 & 7]))
    {
        return;
    }

    int nChance = STATLIST_UnitGetStatValue(pOwner, 166, 0) + STATLIST_UnitGetItemStatOrSkillStatValue(pOwner, 156, 0);
    if (UNITS_GetUnitType(pOwner) == 0)
    {
        D2UnitStrc* pItem = sub_000000014034B000(pOwner);
        nChance += sub_000000014033DEB0(pOwner, pItem, 0, 3, nullptr);
    }

    if (!nChance)
    {
        return;
    }

    D2SeedStrc tSeed;
    if (UNITS_GetUnitType(pOwner) == 0 && sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()) != pOwner)
    {
        nChance = 100;
        sub_0000000140367110(&tSeed, 0);
    }
    else
    {
        sub_0000000140367110(&tSeed, STATLIST_GetUnitBaseStat(pOwner, 328, 0));
    }

    do
    {
        if (nPierce >= 4)
        {
            break;
        }

        if ((int)(SEED_RollRandomNumber(&tSeed) % 100) < nChance)
        {
            ++nPierce;
        }
        else
        {
            bContinue = 0;
        }
    }
    while (bContinue);

    STATLIST_SetUnitStat(pMissile, 328, nPierce, 0);
}
