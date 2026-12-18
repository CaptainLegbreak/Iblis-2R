// 0x0000000140553650  Source/D2Game/Skills/SkillSor.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo025_Enchant (1.14d, Source/D2Game/SKILLS/SkillSor.cpp) and D2MOO (MIT), after
// the verified D2R sibling 0x140552D00: gives the target (the caster when the target is not on its side) the skill's
// state for the aura length calc, with the six aura stats the skill's calcs give.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x74];
    union
    {
        short n74;                                   // +0x74
        short aAuraStatIds74[6];                     // +0x74  (wAuraStat[0..5] in Iblis-Codex)
    };
    unsigned int dwAuraLenCalc;                      // +0x80
    int dwAuraRangeCalc;                             // +0x84
    unsigned int dwAuraStatCalc[6];                  // +0x88
    short nAuraSourceState;                          // +0xA0
};

struct StateListParams
{
    D2UnitStrc* pCaster;
    D2UnitStrc* pTarget;
    int nSkillId;
    int nSkillLevel;
    int nDuration;
    int nExpireFrame;
    int nFlags;
    int nState;
    void* pCallback;
};

struct D2DataTables
{
    unsigned char unk0x00[0x1260];
    unsigned long long nItemStatCostTxtRecordCount;  // +0x1260
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int SUNIT_AreUnitsAligned(D2GameStrc* pGame, D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x000000014048E4D0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
D2StatListStrc* sub_0000000140433D20(StateListParams*); // 0x0000000140433D20
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
void sub_00000001403355A0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403355A0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x0000000140553650
int SKILLS_SrvDo025_Enchant(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 985 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(pSkillsTxtRecord->n74 >= -1 && pSkillsTxtRecord->n74 < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nItemStatCostTxtRecordCount));
    if (pSkillsTxtRecord->n74 < -1 || pSkillsTxtRecord->n74 >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nItemStatCostTxtRecordCount))
    {
        return 0;
    }

#line 990 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < sub_00000001402141A0(pGame->nDataSet));
    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= sub_00000001402141A0(pGame->nDataSet))
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (pTarget && !SUNIT_AreUnitsAligned(pGame, pUnit, pTarget))
    {
        pTarget = pUnit;
    }

    if (!pTarget)
    {
        pTarget = pUnit;
    }

    StateListParams tParams;
    tParams.nFlags = 0;
    tParams.pCallback = nullptr;
    tParams.pCaster = pUnit;
    tParams.pTarget = pTarget;
    tParams.nSkillId = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nDuration = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    tParams.nExpireFrame = -1;
    tParams.nState = pSkillsTxtRecord->nAuraSourceState;
    D2StatListStrc* pStatList = sub_0000000140433D20(&tParams);
    if (!pStatList)
    {
        return 0;
    }

    for (int i = 0; i < 6; ++i)
    {
        if (pSkillsTxtRecord->aAuraStatIds74[i] >= 0 && pSkillsTxtRecord->aAuraStatIds74[i] < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nItemStatCostTxtRecordCount))
        {
            const int nValue = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
            if (nValue)
            {
                STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, pSkillsTxtRecord->aAuraStatIds74[i], nValue, 0);
            }
        }
    }

    sub_00000001403355A0(pTarget, pSkillsTxtRecord->nAuraSourceState, 1);
    return 1;
}
