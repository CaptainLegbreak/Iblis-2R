// Moves a boss's stage on as its life falls or its helpers die, and notes the frame each stage starts.
struct StatList;
struct StatRecord;
struct MonsterStats_1403CF320
{
    char unk0x00[0xB4];
    short nFirstPercent;                    // 0xB4
    short nSecondPercent;                   // 0xB6
};
struct MonsterData_1403CF320
{
    MonsterStats_1403CF320* pMonsterStats;  // 0x00
};
struct Unit
{
    int type;                               // 0x000
    short nClassId;                         // 0x004
    char unk0x06[0xA];
    MonsterData_1403CF320* pMonsterData;    // 0x010
    char unk0x18[0x70];
    StatList* stats;                        // 0x088
    char unk0x90[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct Game_1403CF320
{
    char unk0x00000[0x170];
    int nFrame;                             // 0x00170
    char unk0x00174[0x18FC8 - 0x174];
    int nHelpers;                           // 0x18FC8
    char unk0x18FCC[0x1902C - 0x18FCC];
    int aFirstStageFrame[3];                // 0x1902C
    int aSecondStageFrame[3];               // 0x19038
};
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStats, int nStatAndLayer, StatRecord* pRecord);   // 0x0000000140250F10
void STATLIST_SetUnitStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
int STATLIST_GetMaxLifeFromUnit(Unit* pUnit);   // 0x0000000140256210
bool sub_00000001403CEFE0(Unit* unit, int threshold);   // 0x00000001403CEFE0
// The helpers defined inline have no call here: the link inlined them.

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return nMultiplier * (nValue / nDivisor);
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return nValue * (nMultiplier / nDivisor);
    }
    return nMultiplier * nValue / nDivisor;
}

// A percentage of a maximum: at least 1, at most the maximum itself. The limits are macros and work the percentage out
// again each time.
// 0x00000001403CF060
static __declspec(noinline) int sub_00000001403CF060(int nMaximum, int nPercent)
{
    return D2_MIN(D2_MAX(DATATBLS_ApplyRatio(nMaximum, nPercent, 100), 1), nMaximum);
}

static __forceinline int UNITS_GetStat(Unit* pUnit, int nStat)
{
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, nStat << 16, pRecord);
}
static __forceinline int Larger(int nFirst, int nSecond)
{
    return nFirst >= nSecond ? nFirst : nSecond;
}

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_1403CF320(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x00000001403CF320
void sub_00000001403CF320(Game_1403CF320* pGame, Unit* pUnit)
{
    DroppedBuffer_1403CF320(3);
    const int nDead = 3 - pGame->nHelpers;
    const MonsterStats_1403CF320* pMonsterStats = pUnit->pMonsterData->pMonsterStats;
    const int nMaximum = STATLIST_GetMaxLifeFromUnit(pUnit);
    const int nLife = UNITS_GetStat(pUnit, 6);
    int nStage;
    if (nLife <= sub_00000001403CF060(nMaximum, pMonsterStats->nFirstPercent))
        nStage = (nLife <= sub_00000001403CF060(nMaximum, pMonsterStats->nSecondPercent)) + 1;
    else
        nStage = 0;
    const int nCurrent = UNITS_GetStat(pUnit, 210);
    STATLIST_SetUnitStat(pUnit, 210, Larger(Larger(nDead, nStage), nCurrent), 0);
    if (sub_00000001403CEFE0(pUnit, 1) && UNITS_GetStat(pUnit, 210) < 1)
    {
        const int nClass = pUnit->nClassId;
        if (nClass >= 745 && nClass <= 748)
            pGame->aFirstStageFrame[nClass - 745] = pGame->nFrame;
    }
    else if (sub_00000001403CEFE0(pUnit, 2) && UNITS_GetStat(pUnit, 210) < 2)
    {
        const int nClass = pUnit->nClassId;
        if (nClass >= 745 && nClass <= 748)
            pGame->aSecondStageFrame[nClass - 745] = pGame->nFrame;
    }
    STATLIST_SetUnitStat(pUnit, 211, 3 - pGame->nHelpers, 0);
}
