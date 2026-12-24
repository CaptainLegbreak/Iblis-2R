#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2MonStatsTxt
{
    char unk0x000[0x3C];
    uint8_t nMonStatsFlags[0x102 - 0x3C];   // 0x3C
    short nMinHP[3];                        // 0x102
    short nMaxHP[3];                        // 0x108
    short nAC[3];                           // 0x10E
    short nA1TH[3];                         // 0x114
    short nA2TH[3];                         // 0x11A
    short nS1TH[3];                         // 0x120
    short nExp[3];                          // 0x126
    short nA1MinD[3];                       // 0x12C
    short nA1MaxD[3];                       // 0x132
    short nA2MinD[3];                       // 0x138
    short nA2MaxD[3];                       // 0x13E
    short nS1MinD[3];                       // 0x144
    short nS1MaxD[3];                       // 0x14A
    char unk0x150[0x160 - 0x150];
    short nElMinD[3][3];                    // 0x160
    short nElMaxD[3][3];                    // 0x172
    short nElDur[3][3];                     // 0x184
    char unk0x196[0x1FC - 0x196];
};

struct D2MonLvlTxt
{
    int dwAC[2][3];                         // 0x00
    int dwTH[2][3];                         // 0x18
    int dwHP[2][3];                         // 0x30
    int dwDM[2][3];                         // 0x48
    int dwXP[2][3];                         // 0x60
};

struct D2MonStatsInitStrc
{
    int nMinHP;                             // 0x00
    int nMaxHP;                             // 0x04
    int nAC;                                // 0x08
    int nTH;                                // 0x0C
    int nExp;                               // 0x10
    int nA1MinD;                            // 0x14
    int nA1MaxD;                            // 0x18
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
    char unk0x00[0x1180];
    unsigned long long nMonLvlTxtRecordCount;   // 0x1180
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141D259C0[];   // 0x0000000141D259C0

D2MonStatsTxt* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
D2MonLvlTxt* sub_0000000140265E50(uint8_t nVersion, int nIndex);   // 0x0000000140265E50

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141D259C0[nVersion].pDataTables;
}

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return (int)((long long)nMultiplier * nValue / nDivisor);

        return (int)((unsigned int)nMultiplier * (unsigned int)(nValue / nDivisor));
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return (int)((long long)nMultiplier * nValue / nDivisor);

        return (int)((unsigned int)nValue * (unsigned int)(nMultiplier / nDivisor));
    }

    return (int)((unsigned int)nMultiplier * (unsigned int)nValue) / nDivisor;
}

#define MONSTATS_NORATIO(pRecord) ((pRecord)->nMonStatsFlags[0] & 4)

// Fills the requested parts of a monster's stats (life, defense, experience, attack and elemental damage) for a
// difficulty and level, scaled by monlvl unless the monster has NoRatio; experience first gets the bonus percent.
// 0x0000000140269640
int DATATBLS_CalculateMonsterStatsByLevel(uint8_t nVersion, int nMonsterId, int nGameType, int nDifficulty, int nLevel, int nFlags, D2MonStatsInitStrc* pMonStatsInit, int nExpBonus)
{
    D2MonStatsTxt* pMonStatsTxtRecord = sub_00000001400670E0(nVersion, nMonsterId);
    if (!pMonStatsTxtRecord)
    {
        return 0;
    }

    const int nMaxLevel = (int)DATATBLS_GetDataTables(nVersion)->nMonLvlTxtRecordCount - 1;
    D2MonLvlTxt* pMonLvlTxtRecord = sub_0000000140265E50(nVersion, nLevel < nMaxLevel ? nLevel : nMaxLevel);
    if (!pMonLvlTxtRecord)
    {
        return 0;
    }

    nDifficulty = nDifficulty > 0 ? nDifficulty : 0;
    nDifficulty = nDifficulty < 2 ? nDifficulty : 2;

    const int bExpansion = nGameType != 0;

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
            nExp += DATATBLS_ApplyRatio(nExp, nExpBonus, 100);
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
            pMonStatsInit->nA1MinD = pMonStatsTxtRecord->nA1MinD[nDifficulty];
            pMonStatsInit->nA1MaxD = pMonStatsTxtRecord->nA1MaxD[nDifficulty];
        }
        else
        {
            pMonStatsInit->nTH = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwTH[bExpansion][nDifficulty], pMonStatsTxtRecord->nA1TH[nDifficulty], 100);
            pMonStatsInit->nA1MinD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nA1MinD[nDifficulty], 100);
            pMonStatsInit->nA1MaxD = DATATBLS_ApplyRatio(pMonLvlTxtRecord->dwDM[bExpansion][nDifficulty], pMonStatsTxtRecord->nA1MaxD[nDifficulty], 100);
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
