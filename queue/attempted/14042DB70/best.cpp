// MONSTERMODE_UpdateModeAttackStats: after Iblis-Codex's 1.14d body (Source/D2Game/MONSTER/MonsterEval.cpp), with
// D2R's game settings per unit (0x140377340) and its inlined helpers (stat list lookups, seed rolls, the bonus).
#include <cstring>

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    char _unk0x20[0x68 - 0x20];
    D2StatListStrc* pPrevLink;              // 0x68
};

struct D2StatListExStrc : D2StatListStrc
{
    char _unk0x70[0xD0 - 0x70];
    D2StatListStrc* pMyLastList;            // 0xD0
};

struct D2MonStatsTxt
{
    char _unk0x00[0x87];
    unsigned char nAlign;                   // 0x87
    char _unk0x88[0x150 - 0x88];
    unsigned char nElMode[3];               // 0x150
    unsigned char nElType[3];               // 0x153
    unsigned char nElPct[3][3];             // 0x156
};

struct D2MonsterDataStrc
{
    D2MonStatsTxt* pMonStatsTxt;            // 0x00
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2GameStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char _unk0x30[0x88 - 0x30];
    D2StatListExStrc* pStatListEx;          // 0x88
    char _unk0x90[0xD8 - 0x90];
    D2GameStrc* pGame;                      // 0xD8
    char _unk0xE0[0x1BD - 0xE0];
    unsigned char nDataSet;                 // 0x1BD
};

struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};

struct D2MonSkillInfoStrc
{
    int nMinDamage;                         // 0x00
    int nMaxDamage;                         // 0x04
    int nToHit;                             // 0x08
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

struct Record_1400F94C0;

void sub_00000001403B59F0(D2UnitStrc* pUnit, int nMode, D2MonSkillInfoStrc* pSkillInfo);   // 0x00000001403B59F0
void sub_0000000140254950(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x0000000140254950
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nLayerStat, Record_1400F94C0* pRecord);   // 0x0000000140250F10
// iblis: differs the same object, seen through the types this unit names
int DATATBLS_CalculateMonsterStatsByLevel(unsigned char nVersion, int nMonsterId, int nGameType, int nDifficulty, int nLevel, int nFlags, D2MonStatsInitStrc* pMonStatsInit, int nExpBonus);   // 0x00000001402B13B0
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
// iblis: differs the same object, seen through the types this unit names
extern const int gnDifficultyBonus[9];   // 0x0000000141733C78

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2MonStatsTxt* MONSTEREVAL_GetMonStatsTxt(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pMonStatsTxt;
    return nullptr;
}

inline D2StatListStrc* STATLIST_FindStatListByFlag(D2StatListStrc* pStatList, unsigned int nFlag)
{
    if (pStatList)
    {
        if (pStatList->dwFlags & 0x80000000)
        {
            pStatList = static_cast<D2StatListExStrc*>(pStatList)->pMyLastList;
        }
        while (pStatList)
        {
            if (nFlag & pStatList->dwFlags)
            {
                return pStatList;
            }
            pStatList = pStatList->pPrevLink;
        }
    }
    return nullptr;
}

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    D2StatListExStrc* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx)
    {
        return nullptr;
    }
    if (!(pStatListEx->dwFlags & 0x80000000))
    {
        return nullptr;
    }
    return STATLIST_FindStatListByFlag(pStatListEx, nFlag);
}

__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    D2StatListStrc* pStatList = pUnit->pStatListEx;
    if (!pStatList)
    {
        return 0;
    }
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }
    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline int SUNITPROXY_GetDifficultyScaledBonus(const Style_140377340& tStyle, int nCount)
{
    if (tStyle.nFirst <= 0)
    {
        return 0;
    }

    if (nCount < 2)
    {
        return 0;
    }

    if (nCount < 9)
    {
        return gnDifficultyBonus[nCount];
    }

    return 8 * nCount - 16;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = (unsigned long long)pSeed->nHighSeed + (unsigned long long)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax > 0)
    {
        if ((nMax - 1) & nMax)
        {
            return SEED_RollRandomNumber(pSeed) % nMax;
        }
        return SEED_RollRandomNumber(pSeed) & (nMax - 1);
    }
    return 0;
}

inline void STATLIST_SetStatIfListIsValid(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer)
{
    STATLIST_SetStatValue(pUnit->nDataSet, pStatList, nStatId, nValue, nLayer);
}

// 0x000000014042DB70
void MONSTERMODE_UpdateModeAttackStats(D2UnitStrc* pUnit, int nMode)
{
    D2MonStatsTxt* pRecord = MONSTEREVAL_GetMonStatsTxt(pUnit);
    if (!pRecord)
        return;

    D2MonSkillInfoStrc skill = {};
    sub_00000001403B59F0(pUnit, nMode, &skill);
    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndFlag(pUnit, 1);
    if (!pStatList)
        return;

    sub_0000000140254950(pUnit->nDataSet, pStatList);
    const Style_140377340 tStyle = sub_0000000140377340(pUnit->pGame, pUnit);
    const int difficulty = tStyle.nFirst;
    int gameType = 0;
    if (tStyle.nThird || tStyle.nValue)
        gameType = 1;
    int bonus = 0;
    if (!STATLIST_GetUnitAlignment(pUnit))
    {
        int players = STATLIST_UnitGetStatValue(pUnit, 100, 0);
        players = players < 1 ? 1 : players;
        bonus = SUNITPROXY_GetDifficultyScaledBonus(tStyle, players);
    }

    int minDamage, maxDamage, toHit;
    switch (nMode)
    {
    case 4:
    default:
    {
        D2MonStatsInitStrc init;
        memset(&init, 0, sizeof(init));
        DATATBLS_CalculateMonsterStatsByLevel(pUnit->nDataSet, pUnit->dwClassId, gameType, difficulty, STATLIST_UnitGetStatValue(pUnit, 12, 0), 8, &init, 0);
        minDamage = init.nA1MinD + skill.nMinDamage;
        maxDamage = init.nA1MaxD + skill.nMaxDamage;
        toHit = init.nTH + skill.nToHit;
        break;
    }
    case 7:
    case 8:
    {
        D2MonStatsInitStrc init;
        memset(&init, 0, sizeof(init));
        DATATBLS_CalculateMonsterStatsByLevel(pUnit->nDataSet, pUnit->dwClassId, gameType, difficulty, STATLIST_UnitGetStatValue(pUnit, 12, 0), 32, &init, 0);
        minDamage = skill.nMinDamage + init.nS1MinD;
        maxDamage = skill.nMaxDamage + init.nS1MaxD;
        toHit = skill.nToHit + init.nTH;
        break;
    }
    case 5:
    {
        D2MonStatsInitStrc init;
        memset(&init, 0, sizeof(init));
        DATATBLS_CalculateMonsterStatsByLevel(pUnit->nDataSet, pUnit->dwClassId, gameType, difficulty, STATLIST_UnitGetStatValue(pUnit, 12, 0), 16, &init, 0);
        minDamage = init.nA2MinD + skill.nMinDamage;
        maxDamage = init.nA2MaxD + skill.nMaxDamage;
        toHit = init.nTH + skill.nToHit;
        break;
    }
    }

    if (tStyle.nSecond == 1)
    {
        if (tStyle.nFirst && pRecord->nAlign != 1)
        {
            minDamage = 10 * minDamage / 12;
            maxDamage = 10 * maxDamage / 12;
            toHit = 10 * toHit / 15;
        }
    }
    else if (bonus)
    {
        minDamage += minDamage * bonus / 128;
        maxDamage += maxDamage * bonus / 128;
        toHit += toHit * bonus / 128;
    }

    STATLIST_SetStatIfListIsValid(pUnit, pStatList, 21, minDamage, 0);
    STATLIST_SetStatIfListIsValid(pUnit, pStatList, 22, maxDamage, 0);
    STATLIST_SetStatIfListIsValid(pUnit, pStatList, 19, toHit, 0);

    for (int i = 0; i < 3; ++i)
    {
        if (pRecord->nElMode[i] > 0 && nMode == pRecord->nElMode[i])
        {
            if (pRecord->nElPct[i][difficulty] > 0 && (pRecord->nElPct[i][difficulty] >= 100 || (int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100) < pRecord->nElPct[i][difficulty]))
            {
                D2MonStatsInitStrc init;
                memset(&init, 0, sizeof(init));
                DATATBLS_CalculateMonsterStatsByLevel(pUnit->nDataSet, pUnit->dwClassId, gameType, difficulty, STATLIST_UnitGetStatValue(pUnit, 12, 0), 64 + i, &init, 0);
                int minElement = init.nElMinD;
                int maxElement = init.nElMaxD;
                int duration = init.nElDur;
                if (tStyle.nSecond != 1 && bonus)
                {
                    minElement += minElement * bonus / 128;
                    maxElement += maxElement * bonus / 128;
                    duration += duration * bonus / 128;
                }

                unsigned char element = pRecord->nElType[i];
                if (element == 10)
                {
                    element = SEED_RollLimitedRandomNumber(&pUnit->pSeed, 5) + 1;
                    if (!duration)
                        duration = 25;
                }

                const unsigned char nVersion = pUnit->nDataSet;
                switch (element)
                {
                case 1:
                    STATLIST_SetStatValue(nVersion, pStatList, 48, minElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 49, maxElement, 0);
                    break;
                case 2:
                    STATLIST_SetStatValue(nVersion, pStatList, 50, minElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 51, maxElement, 0);
                    break;
                case 3:
                    STATLIST_SetStatValue(nVersion, pStatList, 52, minElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 53, maxElement, 0);
                    break;
                case 4:
                    STATLIST_SetStatValue(nVersion, pStatList, 54, minElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 55, maxElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 56, duration, 0);
                    break;
                case 5:
                    STATLIST_SetStatValue(nVersion, pStatList, 57, 10 * minElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 58, 10 * maxElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 59, 2 * duration, 0);
                    break;
                case 6:
                    STATLIST_SetStatValue(nVersion, pStatList, 60, minElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 61, maxElement, 0);
                    break;
                case 7:
                    STATLIST_SetStatValue(nVersion, pStatList, 62, minElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 63, maxElement, 0);
                    break;
                case 8:
                    STATLIST_SetStatValue(nVersion, pStatList, 64, minElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 65, maxElement, 0);
                    break;
                case 9:
                    STATLIST_SetStatValue(nVersion, pStatList, 66, duration, 0);
                    break;
                case 11:
                    STATLIST_SetStatValue(nVersion, pStatList, 316, minElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 317, maxElement, 0);
                    STATLIST_SetStatValue(nVersion, pStatList, 315, duration, 0);
                    break;
                }
            }
        }
    }
}
