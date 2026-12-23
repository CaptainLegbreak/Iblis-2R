// Adapted from Iblis-Codex SKILLS_SrvDo086_MaggotDown (1.14d, Source/D2Game/Skills/SkillMonst.cpp) and D2MOO (MIT).
// DATATBLS_ApplyRatio as the verified D2R damage units write it (0x14051F4D0).

// The unit helpers and the stat lookup have no call here: the link inlined them, so they are defined inline.

#include "D2Assert.h"

struct D2GameStrc;
struct Record_1400F94C0;
struct D2ObjectDataStrc;
struct D2ObjectsTxt;
struct D2SkillsTxt;
struct StatList;
struct D2UnitStrc;

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;                 // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x190];
    int dwCalc1;                            // 0x190
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x8];
    unsigned int mode;                // 0x0C
    D2ObjectDataStrc* pObjectData;          // 0x10
    char unk0x18[0x3C];
    unsigned int dwSeqSpeed;                // 0x54
    char unk0x58[0x4];
    int nCurrentFramePrecise;            // 0x5C
    char unk0x60[0x4];
    int nFrameCountPrecise;                // 0x64
    char unk0x68[0x20];
    StatList* stats;          // 0x88
    char unk0x90[0x94];
    unsigned int dwFlagEx;                   // 0x124
    char unk0x128[0x95];
    unsigned char tableIndex;                 // 0x1BD
};

struct D2ObjectsTxt
{
    char unk0x00[0x98];
    int dwFrameCnt[8];                      // 0x98
};

struct D2ObjectDataStrc
{
    D2ObjectsTxt* pObjectTxt;               // 0x00
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char nItemsTxtVersion, int nSkillId);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
int sub_00000001402C1610(unsigned char nItemsTxtVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
Record_1400F94C0* sub_00000001400F94C0(unsigned char nDataFlag, int nStatId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nLayer_StatId, Record_1400F94C0* pItemStatCostTxtRecord);   // 0x0000000140250F10
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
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

inline void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet)
{

    D2_ASSERT(pUnit);
    if (pUnit)
    {
        unsigned int dwFlagEx = pUnit->dwFlagEx;
        if (bSet)
           pUnit->dwFlagEx = dwFlagEx | 0x40;
        else
           pUnit->dwFlagEx = dwFlagEx & ~0x40u;
    }
}

inline void UNITS_GetShiftedFrameMetrics(D2UnitStrc* ptUnit, int* pFrameNo, int* pFrameCount)
{

    D2_ASSERT(ptUnit);

    if (ptUnit->dwUnitType == UNIT_OBJECT)
    {
        *pFrameNo = ptUnit->nCurrentFramePrecise >> 8;
        *pFrameCount = ptUnit->pObjectData->pObjectTxt->dwFrameCnt[ptUnit->mode];
    }
    else
    {
        *pFrameNo = ptUnit->nCurrentFramePrecise >> 8;
        *pFrameCount = ptUnit->nFrameCountPrecise >> 8;
    }
}

inline void UNITS_SetSequenceSpeed(D2UnitStrc* pUnit, int nSpeed)
{

    D2_ASSERT(pUnit);
    pUnit->dwSeqSpeed = static_cast<unsigned int>(nSpeed) << 8;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    Record_1400F94C0* pItemStatCostTxtRecord = sub_00000001400F94C0(pUnit->tableIndex, nStatId);
    if (!pItemStatCostTxtRecord)
        return 0;
    return GetTotal(stats, (nStatId << 16) + nLayer, pItemStatCostTxtRecord);
}

// 0x0000000140475D60
int SKILLS_SrvDo086_MaggotDown(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    int nFrameNo;
    int nFrameCount;
    UNITS_GetShiftedFrameMetrics(pUnit, &nFrameNo, &nFrameCount);
    if (nFrameNo <= 0)
    {
        UNITS_SetSequenceSpeed(pUnit, 0);
    }

    const int nPercentage = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc1, nSkillId, nSkillLevel);
    if (nPercentage > 0)
    {
        int nHitpoints = STATLIST_UnitGetStatValue(pUnit, 6, 0);
        const int nMaxHp = STATLIST_GetMaxLifeFromUnit(pUnit);
        nHitpoints += DATATBLS_ApplyRatio(nHitpoints, nPercentage, 100);
        STATLIST_SetUnitStat(pUnit, 6, nHitpoints < nMaxHp ? nHitpoints : nMaxHp, 0);
    }

    return 1;
}
