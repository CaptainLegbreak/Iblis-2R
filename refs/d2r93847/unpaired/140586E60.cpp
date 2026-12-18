// 0x0000000140586E60  D2Game\src\Skills\SkillEMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo131_OverseerWhip (1.14d 0x005D1F70) with SkillChanceSucceeds and
// SKILLS_ApplyAuraStateToTarget inlined as in the original; D2R asserts the aura target state is a valid state
// (line 679) before checking it.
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
    char _unk0x00[0x80];
    int dwAuraLenCalc;                               // +0x80
    char _unk0x84[0x1E];
    short wAuraTargetState;                          // +0xA2
    char _unk0xA4[0xEC];
    int dwCalc190;                                   // +0x190
};

struct D2DataTables
{
    unsigned char pad0x000[0x298];
    unsigned long long nStatesTxtRecordCount;        // +0x298
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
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

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_00000001401A2D90(D2UnitStrc* pUnit);   // 0x00000001401A2D90
short sub_0000000140105470(unsigned char nDataSet, int nMonsterId);   // 0x0000000140105470
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void sub_00000001405850A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel);   // 0x00000001405850A0
D2StatListStrc* sub_0000000140433D20(StateListParams*); // 0x0000000140433D20
void sub_0000000140574480(D2UnitStrc*, D2StatListStrc*, const D2SkillsTxt*, int, int);   // 0x0000000140574480

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nValue = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nValue);
    pSeed->nHighSeed = static_cast<unsigned int>(nValue >> 32);
    return static_cast<unsigned int>(nValue);
}

static __forceinline void SKILLS_ApplyAuraStateToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return;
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
    tParams.nState = pSkillsTxtRecord->wAuraTargetState;
    D2StatListStrc* pStatList = sub_0000000140433D20(&tParams);
    if (pStatList)
    {
        sub_0000000140574480(pUnit, pStatList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    }
}

// 0x0000000140586E60
int SKILLS_SrvDo131_OverseerWhip(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 679 "D2Game\\src\\Skills\\SkillEMonst.cpp"
    D2_ASSERT(pSkillsTxtRecord->wAuraTargetState >= 0 && pSkillsTxtRecord->wAuraTargetState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount));
    if (pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount))
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget || sub_000000014034C2C0(pTarget))
    {
        return 0;
    }

    if (UNITS_GetUnitType(pTarget) == 1 && sub_0000000140105470(pGame->nDataSet, sub_00000001401A2D90(pTarget)) == 0x1C5)
    {
        const int nChance = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc190, nSkillId, nSkillLevel);
        if (static_cast<int>(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) >= nChance && !STATES_CheckState(pTarget, pSkillsTxtRecord->wAuraTargetState))
        {
            sub_00000001405850A0(pGame, pUnit, pTarget, nSkillId, nSkillLevel);
            return 1;
        }
    }

    SKILLS_ApplyAuraStateToTarget(pGame, pUnit, pTarget, nSkillId, nSkillLevel);
    return 1;
}
