#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x101];
    unsigned char nGameType;                // 0x101
    char p102[2];
    unsigned char nDifficulty;              // 0x104
    char p105;
    unsigned char nItemsTxtVersion;         // 0x106
    char p107;
    int dwGameType;                         // 0x108
};
struct D2DynamicPathStrc
{
    char p000[0x70];
    D2UnitStrc* pTargetUnit;                // 0x070
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int nX;                                 // 0x010
    int nY;                                 // 0x014
};
struct D2StatListStrc;
struct D2SkillListStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char p008[0x20];
    unsigned int nSeedLow;                  // 0x028
    unsigned int nSeedHigh;                 // 0x02C
    char p030[0x08];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; // 0x038
    char p040[0x48];
    D2StatListStrc* pStats;                 // 0x088
    char p090[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x89];
    unsigned char tableIndex;               // 0x1BD
};
struct D2SkillsTxt
{
    char p000[0x112];
    unsigned char nPetType;                 // 0x112
    char p113;
    int dwPetMax;                           // 0x114
};
struct D2DataTablesStrc
{
    char p000[0x1300];
    int nPetTypeTxtRecordCount;             // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2MonStatsInitStrc
{
    int nMinHP;                             // 0x00
    int nMaxHP;                             // 0x04
    char p008[0x30];
};

D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);  // 0x000000014006CD90
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);       // 0x0000000140378760
int sub_000000014045A750(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget); // 0x000000014045A750
void sub_0000000140459D10(D2GameStrc* pGame, D2UnitStrc* pUnit);       // 0x0000000140459D10
void sub_000000014045ED80(D2GameStrc* pGame, D2UnitStrc* pTarget);     // 0x000000014045ED80
void sub_00000001402B13B0(unsigned char nVersion, int nClassId, int bExpansion, int nDifficulty,
                          int nLevel, int nOne, D2MonStatsInitStrc* pInit, int nZero); // 0x00000001402B13B0
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStat); // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStats, int nLayerStat, Record_1400F94C0* pRecord); // 0x0000000140250F10
void sub_0000000140254410(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer); // 0x0000000140254410
int sub_0000000140116EB0(int nValue, int nMultiplier, int nDivisor);   // 0x0000000140116EB0
void sub_000000014045C8F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget,
                          int nSkill, int nLevel, int nOwnerGUID, int nZero); // 0x000000014045C8F0
void sub_000000014045F050(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkill, int nLevel); // 0x000000014045F050
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel); // 0x00000001402C1610
struct SummonLocal
{
    int a, b, c;
};
void sub_0000000140363A00(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget,
                          int nPetType, int nPetMax, SummonLocal* pLocal); // 0x0000000140363A00
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pTarget, int nUnused, int nNode); // 0x00000001404367B0
void sub_000000014026BA30(D2UnitStrc* pTarget);                        // 0x000000014026BA30

static inline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

// 0x000000014045F370
int sub_000000014045F370(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!nSkillId)
        return 0;

    unsigned char nPetType = pSkillsTxtRecord->nPetType;
    const int nPetTypeCount = GetTables(pGame->nItemsTxtVersion)->nPetTypeTxtRecordCount;
    if (nPetType >= nPetTypeCount)
        nPetType = 0;

    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return 0;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    if (pTarget == pUnit)
        pTarget = nullptr;
    if (!pTarget)
        return 0;

    if (!sub_000000014045A750(pGame, pUnit, pTarget))
        return 0;

    sub_0000000140459D10(pGame, pUnit);
    sub_000000014045ED80(pGame, pTarget);

    const int bExpansion = (pGame->nGameType || pGame->dwGameType) ? 1 : 0;
    D2MonStatsInitStrc tMonStatsInit = {};

    int nTargetLevel = 0;
    if (pTarget->pStats)
    {
        Record_1400F94C0* pLevelRecord = sub_00000001400F94C0(pTarget->tableIndex, 0xC);
        if (pLevelRecord)
            nTargetLevel = sub_0000000140250F10(pTarget->pStats, 0xC0000, pLevelRecord);
    }

    sub_00000001402B13B0(pGame->nItemsTxtVersion, pTarget->dwClassId, bExpansion,
                         pGame->nDifficulty, nTargetLevel, 1, &tMonStatsInit, 0);

    int nRange = tMonStatsInit.nMaxHP - tMonStatsInit.nMinHP + 1;
    unsigned int nRolled = 0;
    if (nRange > 0)
    {
        unsigned long long nSeed = (unsigned long long)pTarget->nSeedLow * 0x6AC690C5ull + pTarget->nSeedHigh;
        pTarget->nSeedLow = (unsigned int)nSeed;
        if (nRange & (nRange - 1))
        {
            pTarget->nSeedHigh = (unsigned int)(nSeed >> 32);
            nRolled = (unsigned int)nSeed % (unsigned int)nRange;
        }
        else
        {
            pTarget->nSeedHigh = (unsigned int)(nSeed >> 32);
            nRolled = (unsigned int)nSeed & (unsigned int)(nRange - 1);
        }
    }
    else
    {
        nRolled = 0;
    }

    const int nNewHp = (int)((nRolled + (unsigned int)tMonStatsInit.nMinHP) << 8);
    sub_0000000140254410(pTarget, 7, nNewHp, 0);
    sub_0000000140254410(pTarget, 6, nNewHp, 0);

    int nUnitLevel = 0;
    if (pUnit->pStats)
    {
        Record_1400F94C0* pLevelRecord = sub_00000001400F94C0(pUnit->tableIndex, 0xC);
        if (pLevelRecord)
            nUnitLevel = sub_0000000140250F10(pUnit->pStats, 0xC0000, pLevelRecord);
    }
    int nTargetLevel2 = 0;
    if (pTarget->pStats)
    {
        Record_1400F94C0* pLevelRecord = sub_00000001400F94C0(pTarget->tableIndex, 0xC);
        if (pLevelRecord)
        {
            nTargetLevel2 = sub_0000000140250F10(pTarget->pStats, 0xC0000, pLevelRecord);
            if (nTargetLevel2 && nUnitLevel < nTargetLevel2)
            {
                int nHitpoints = sub_0000000140116EB0(nNewHp, nUnitLevel, nTargetLevel2);
                if (nHitpoints < 1)
                    nHitpoints = 1;
                sub_0000000140254410(pTarget, 7, nHitpoints, 0);
                sub_0000000140254410(pTarget, 6, nHitpoints, 0);
                sub_0000000140254410(pTarget, 0xC, nUnitLevel, 0);
            }
        }
    }

    sub_000000014045C8F0(pGame, pUnit, pTarget, nSkillId, nSkillLevel, pUnit->dwOwnerGUID, 0);
    sub_000000014045F050(pGame, pUnit, pTarget, nSkillId, nSkillLevel);

    const int nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwPetMax, nSkillId, nSkillLevel);
    SummonLocal tLocal = {};
    sub_0000000140363A00(pGame, pUnit, pTarget, nPetType, nPetMax, &tLocal);
    sub_00000001404367B0(pGame, pTarget, 0, pUnit->nNode);
    sub_000000014026BA30(pTarget);
    return 1;
}
