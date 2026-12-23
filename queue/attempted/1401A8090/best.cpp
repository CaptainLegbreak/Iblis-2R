#include "D2Assert.h"

// Client units: (re)creates a monster's light. Monsters with the random-light flag get three random colour bytes from the
// unit's seed; the others take MonStats2's light colour (D2Client/UNIT).

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
};

struct Light_140097E80;

struct List_1400E42B0
{
    char _unk0x00[0x18];
    int nRadius;                            // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x28 - 0x18];
    D2SeedStrc tSeed;                       // 0x28
    char _unk0x30[0xA8 - 0x30];
    List_1400E42B0* pLight;                 // 0xA8
    int nLightRadius;                       // 0xB0
    char _unk0xB4[0x1BD - 0xB4];
    unsigned char nDataSet;                 // 0x1BD
};

struct MonsterStats
{
    char _unk0x00[0x11F];
    unsigned char nLightB;                  // 0x11F
    unsigned char nLightG;                  // 0x120
    unsigned char nLightR;                  // 0x121
};

struct Owner_1400E42B0;

MonsterStats* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
List_1400E42B0* sub_0000000140097E80(Owner_1400E42B0* pOwner, int nKind, unsigned int nCount, char nArg3, char nFirst, char nSecond, char nThird);   // 0x0000000140097E80
void sub_0000000140098090(Light_140097E80* pLight);   // 0x0000000140098090

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

static __forceinline void UNITS_CreateLight(D2UnitStrc* pUnit, char nRed, char nGreen, char nBlue)
{
    pUnit->pLight = sub_0000000140097E80((Owner_1400E42B0*)pUnit, 0, 7, 0, nBlue, nGreen, nRed);
}

// 0x00000001401A8090
void sub_00000001401A8090(D2UnitStrc* pUnit, int nUnused, int bCreate)
{
    if (!bCreate)
    {
        return;
    }

    D2_ASSERT(pUnit);
    const unsigned char nDataSet = pUnit->nDataSet;
    if (pUnit->pLight)
    {
        sub_0000000140098090((Light_140097E80*)pUnit->pLight);
        pUnit->pLight = nullptr;
    }

    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlag & 4))
    {
        const char nRed = (char)SEED_RollRandomNumber(&pUnit->tSeed);
        const char nGreen = (char)SEED_RollRandomNumber(&pUnit->tSeed);
        const char nBlue = (char)SEED_RollRandomNumber(&pUnit->tSeed);
        UNITS_CreateLight(pUnit, nRed, nGreen, nBlue);
    }
    else
    {
        MonsterStats* pMonStats = sub_000000014006CB50(nDataSet, pUnit->dwClassId);
        if (!pMonStats)
        {
            return;
        }
        UNITS_CreateLight(pUnit, pMonStats->nLightR, pMonStats->nLightG, pMonStats->nLightB);
    }

    D2_ASSERT(pUnit->pLight);
    pUnit->nLightRadius = pUnit->pLight->nRadius >> 3;
}
