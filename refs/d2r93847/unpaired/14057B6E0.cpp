// Adapted from Iblis-Codex SKILLS_SrvDo086_MaggotDown (1.14d, Source/D2Game/Skills/SkillMonst.cpp) and D2MOO (MIT).
// DATATBLS_ApplyRatio as the verified D2R damage units write it (0x14051F4D0).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x000[0x190];
    int dwCalc1;                                     // +0x190
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId); // 0x0000000140097790
int sub_00000001402F4D20(D2UnitStrc* pUnit); // 0x00000001402F4D20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
void UNITS_GetShiftedFrameMetrics(D2UnitStrc* pUnit, int* pFrameNo, int* pFrameCount);   // 0x0000000140349E70
void UNITS_SetSequenceSpeed(D2UnitStrc* pUnit, int nSpeed);   // 0x000000014034D9E0
void sub_000000014034E790(D2UnitStrc* pUnit, int bOn); // 0x000000014034E790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x00000001403B5160

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// 0x000000014057B6E0
int SKILLS_SrvDo086_MaggotDown(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    sub_000000014034E790(pUnit, 1);

    int nFrameNo;
    int nFrameCount;
    UNITS_GetShiftedFrameMetrics(pUnit, &nFrameNo, &nFrameCount);
    if (nFrameNo <= 0)
    {
        UNITS_SetSequenceSpeed(pUnit, 0);
    }

    const int nPercentage = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc1, nSkillId, nSkillLevel);
    if (nPercentage > 0)
    {
        int nHitpoints = STATLIST_UnitGetStatValue(pUnit, 6, 0);
        const int nMaxHp = sub_00000001402F4D20(pUnit);
        nHitpoints += DATATBLS_ApplyRatio(nHitpoints, nPercentage, 100);
        STATLIST_SetUnitStat(pUnit, 6, nHitpoints < nMaxHp ? nHitpoints : nMaxHp, 0);
    }

    return 1;
}
