#include "D2Assert.h"


typedef unsigned char uint8_t;

typedef short Shorts3[3];

struct Record_1400670E0
{
    char unk0x000[0x3C];
    uint8_t nFlags3C;                       // 0x3C
    char unk0x03D[0x102 - 0x3D];
    Shorts3 nMinHP;                         // 0x102
    Shorts3 nMaxHP;                         // 0x108
    Shorts3 nAC;                            // 0x10E
    Shorts3 nA1TH;                          // 0x114
    Shorts3 nA2TH;                          // 0x11A
    Shorts3 nS1TH;                          // 0x120
    Shorts3 nExp;                           // 0x126
    Shorts3 nA1MinD;                        // 0x12C
    Shorts3 nA1MaxD;                        // 0x132
    Shorts3 nA2MinD;                        // 0x138
    Shorts3 nA2MaxD;                        // 0x13E
    Shorts3 nS1MinD;                        // 0x144
    Shorts3 nS1MaxD;                        // 0x14A
    char unk0x150[0x160 - 0x150];
    Shorts3 nElMinD[3];                     // 0x160
    Shorts3 nElMaxD[3];                     // 0x172
    Shorts3 nElDur[3];                      // 0x184
    char unk0x196[0x1FC - 0x196];
};

// One value for each difficulty.
struct Ints3
{
    int a[3];
    const int& operator[](int n) const { return a[n]; }
};
struct Record_140265E50
{
    Ints3 dwAC[2];                          // 0x00
    Ints3 dwTH[2];                          // 0x18
    Ints3 dwHP[2];                          // 0x30
    Ints3 dwDM[2];                          // 0x48
    Ints3 dwXP[2];                          // 0x60
};

struct D2MonStatsInitStrc
{
    int nMinHP;                             // 0x00
    int nMaxHP;                             // 0x04
    int nAC;                                // 0x08
    int nTH;                                // 0x0C
    int nExp;                               // 0x10
    int nMinD;                              // 0x14
    int nMaxD;                              // 0x18
    int nA2MinD;                            // 0x1C
    int nA2MaxD;                            // 0x20
    int nS1MinD;                            // 0x24
    int nS1MaxD;                            // 0x28
    int nElMinD;                            // 0x2C
    int nElMaxD;                            // 0x30
    int nElDur;                             // 0x34
};

struct D2DataTablesStrc
{
    char unk0x00[0x1148];
    unsigned long long nMonLvlTxtRecordCount;   // 0x1148
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
Record_140265E50* sub_0000000140265E50(uint8_t nVersion, int nIndex);   // 0x0000000140265E50

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// a * b / d without an overflow. The two empty loops are non-original: they make no code and only settle which factor of the
// products goes to which register; ordinary code was tried first (the wide products as casts, locals and helpers, if/else and
// early returns, the overflow check as it is in the Debug build).
inline int DATATBLS_ApplyRatio(int a, int b, int d)
{
    if (d == 0)
        return 0;
    if (a > 0x100000)
    {
        if (d > (a >> 4))
        {
            return (int)((long long)a * b / d);
        }
        else
        {
            for (int nNone = 0; nNone < 0; ++nNone) {}   // non-original, see above
            return (a / d) * b;
        }
    }
    for (int nNone = 0; nNone < 0; ++nNone) {}   // non-original, see above
    if (b > 0x10000)
    {
        if (d > (b >> 4))
        {
            return (int)((long long)a * b / d);
        }
        else
        {
            return (b / d) * a;
        }
    }
    return (a * b) / d;
}

#define MONSTATS_NORATIO(pRecord) ((pRecord)->nFlags3C & 4)

// Fills the requested parts of a monster's stats (life, defense, experience, attack and elemental damage) for a
// difficulty and level, scaled by monlvl unless the monster has NoRatio; experience first gets the bonus percent.
// Why pMonStatsInit is __restrict: nothing else the function reads can overlap it. The function's address is taken nowhere in
// the image, and each of its 18 calls passes the address of a local record in the caller's own stack frame: 0x1401CB018,
// 0x1401CB5D7, 0x1401CC22D, 0x1401CCE92, 0x14035DAC5, 0x14038A6E1, 0x1403D6051, 0x1403D60E4, 0x1403D6177, 0x1403D638C,
// 0x1403DB8B8, 0x1403DEC27, 0x14041267A, 0x140413DD1, 0x140C9CCC1, 0x140C9D014, 0x140C9D0A0 and 0x140C9D129. What it reads are
// the two records that 0x1400670E0 and 0x140265E50 find in the loaded data tables, which lie on no stack.
// 0x0000000140269640
int DATATBLS_CalculateMonsterStatsByLevel(uint8_t nVersion, int nMonsterId, int nGameType, int nDifficulty, int nLevel, int nFlags, D2MonStatsInitStrc* __restrict pMonStatsInit, int nExpBonus)
{
    Record_1400670E0* pMonStatsTxtRecord = sub_00000001400670E0(nVersion, nMonsterId);
    if (!pMonStatsTxtRecord)
    {
        return 0;
    }

    const int nMaxLevel = (int)DATATBLS_GetDataTables(nVersion)->nMonLvlTxtRecordCount - 1;
    const Record_140265E50* pMonLvlTxtRecord = sub_0000000140265E50(nVersion, nLevel < nMaxLevel ? nLevel : nMaxLevel);
    if (!pMonLvlTxtRecord)
    {
        return 0;
    }

    nDifficulty = (nDifficulty > 0 ? nDifficulty : 0) < 2 ? (nDifficulty > 0 ? nDifficulty : 0) : 2;

    const int bExpansion = nGameType ? 1 : 0;

    if (nFlags & 1)
    {
        if (MONSTATS_NORATIO(pMonStatsTxtRecord))
        {
            pMonStatsInit->nMinHP = pMonStatsTxtRecord->nMinHP[nDifficulty];
            pMonStatsInit->nMaxHP = pMonStatsTxtRecord->nMaxHP[nDifficulty];
        }
        else
        {
            pMonStatsInit->nMinHP = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwHP[bExpansion][nDifficulty], pMonStatsTxtRecord->nMinHP[nDifficulty], 100);
            pMonStatsInit->nMaxHP = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwHP[bExpansion][nDifficulty], pMonStatsTxtRecord->nMaxHP[nDifficulty], 100);
        }
    }

    if (nFlags & 2)
    {
        if (MONSTATS_NORATIO(pMonStatsTxtRecord))
        {
            pMonStatsInit->nAC = pMonStatsTxtRecord->nAC[nDifficulty];
        }
        else
        {
            pMonStatsInit->nAC = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwAC[bExpansion][nDifficulty], pMonStatsTxtRecord->nAC[nDifficulty], 100);
        }
    }

    if (nFlags & 4)
    {
        short nExp = pMonStatsTxtRecord->nExp[nDifficulty];
        if (nExpBonus)
        {
            nExp = nExp + DATATBLS_ApplyRatio(nExp, nExpBonus, 100);
        }

        if (MONSTATS_NORATIO(pMonStatsTxtRecord))
        {
            pMonStatsInit->nExp = nExp;
        }
        else
        {
            pMonStatsInit->nExp = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwXP[bExpansion][nDifficulty], nExp, 100);
        }
    }

    if (nFlags & 8)
    {
        if (MONSTATS_NORATIO(pMonStatsTxtRecord))
        {
            pMonStatsInit->nTH = pMonStatsTxtRecord->nA1TH[nDifficulty];
            pMonStatsInit->nMinD = pMonStatsTxtRecord->nA1MinD[nDifficulty];
            pMonStatsInit->nMaxD = pMonStatsTxtRecord->nA1MaxD[nDifficulty];
        }
        else
        {
            pMonStatsInit->nTH = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwTH[bExpansion][nDifficulty], pMonStatsTxtRecord->nA1TH[nDifficulty], 100);
            pMonStatsInit->nMinD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nA1MinD[nDifficulty], 100);
            pMonStatsInit->nMaxD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nA1MaxD[nDifficulty], 100);
        }
    }

    if (nFlags & 0x10)
    {
        if (MONSTATS_NORATIO(pMonStatsTxtRecord))
        {
            pMonStatsInit->nTH = pMonStatsTxtRecord->nA2TH[nDifficulty];
            pMonStatsInit->nA2MinD = pMonStatsTxtRecord->nA2MinD[nDifficulty];
            pMonStatsInit->nA2MaxD = pMonStatsTxtRecord->nA2MaxD[nDifficulty];
        }
        else
        {
            pMonStatsInit->nTH = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwTH[bExpansion][nDifficulty], pMonStatsTxtRecord->nA2TH[nDifficulty], 100);
            pMonStatsInit->nA2MinD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nA2MinD[nDifficulty], 100);
            pMonStatsInit->nA2MaxD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nA2MaxD[nDifficulty], 100);
        }
    }

    if (nFlags & 0x20)
    {
        if (MONSTATS_NORATIO(pMonStatsTxtRecord))
        {
            pMonStatsInit->nTH = pMonStatsTxtRecord->nS1TH[nDifficulty];
            pMonStatsInit->nS1MinD = pMonStatsTxtRecord->nS1MinD[nDifficulty];
            pMonStatsInit->nS1MaxD = pMonStatsTxtRecord->nS1MaxD[nDifficulty];
        }
        else
        {
            pMonStatsInit->nTH = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwTH[bExpansion][nDifficulty], pMonStatsTxtRecord->nS1TH[nDifficulty], 100);
            pMonStatsInit->nS1MinD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nS1MinD[nDifficulty], 100);
            pMonStatsInit->nS1MaxD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nS1MaxD[nDifficulty], 100);
        }
    }

    if (nFlags & 0x40)
    {
        if (MONSTATS_NORATIO(pMonStatsTxtRecord))
        {
            pMonStatsInit->nS1MinD = pMonStatsTxtRecord->nElMinD[0][nDifficulty];
            pMonStatsInit->nS1MaxD = pMonStatsTxtRecord->nElMaxD[0][nDifficulty];
        }
        else
        {
            pMonStatsInit->nElMinD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nElMinD[0][nDifficulty], 100);
            pMonStatsInit->nElMaxD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nElMaxD[0][nDifficulty], 100);
        }

        pMonStatsInit->nElDur = pMonStatsTxtRecord->nElDur[0][nDifficulty];
    }

    if (nFlags & 0x80)
    {
        if (MONSTATS_NORATIO(pMonStatsTxtRecord))
        {
            pMonStatsInit->nS1MinD = pMonStatsTxtRecord->nElMinD[1][nDifficulty];
            pMonStatsInit->nS1MaxD = pMonStatsTxtRecord->nElMaxD[1][nDifficulty];
        }
        else
        {
            pMonStatsInit->nElMinD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nElMinD[1][nDifficulty], 100);
            pMonStatsInit->nElMaxD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nElMaxD[1][nDifficulty], 100);
        }

        pMonStatsInit->nElDur = pMonStatsTxtRecord->nElDur[1][nDifficulty];
    }

    if (nFlags & 0x100)
    {
        if (MONSTATS_NORATIO(pMonStatsTxtRecord))
        {
            pMonStatsInit->nS1MinD = pMonStatsTxtRecord->nElMinD[2][nDifficulty];
            pMonStatsInit->nS1MaxD = pMonStatsTxtRecord->nElMaxD[2][nDifficulty];
        }
        else
        {
            pMonStatsInit->nElMinD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nElMinD[2][nDifficulty], 100);
            pMonStatsInit->nElMaxD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nElMaxD[2][nDifficulty], 100);
        }

        pMonStatsInit->nElDur = pMonStatsTxtRecord->nElDur[2][nDifficulty];
    }

    return 1;
}
