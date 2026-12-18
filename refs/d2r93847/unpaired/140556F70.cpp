// 0x0000000140556F70  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo006_InnerSight_SlowMissiles (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and
// D2MOO (MIT): gives the units in the aura's range the skill's target state for its length with all six of its aura
// stats (D2R keeps them in two blz::arrays). The aura is skipped when 0x140432C40 refuses it.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2WarlockDamageContext;
struct D2WarlockDamagePayload;

using Size = unsigned long long;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

template <typename T, int N>
struct D2BlzArray
{
    T aValues[N];

    __forceinline T& operator[](Size n)
    {
        if (!(n < N))
        {
            if ([&](...) -> bool
            {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
                const Size nSize = N;
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return aValues[n];
    }
};

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x70];
    unsigned int dwAuraFilter;                       // +0x70
    union
    {
        short n74;                                   // +0x74
        short aAuraStatIds74[6];                     // +0x74  (wAuraStat[0..5] in Iblis-Codex)
    };
    int dwAuraLenCalc;                               // +0x80
    int dwAuraRangeCalc;                             // +0x84
    unsigned int dwAuraStatCalc[6];                  // +0x88
    char _unk0xA0[0x2];
    short wAuraTargetState;                          // +0xA2
};

struct D2DataTables
{
    char _unk0x00[0x298];
    unsigned long long nStatesTxtRecordCount;        // +0x298
};

// What the aura callback gets for every unit in range.
struct D2SrvDo06Strc
{
    int nSkillId;                                    // +0x00
    int nSkillLevel;                                 // +0x04
    int nDuration;                                   // +0x08
    int nAuraTargetState;                            // +0x0C
    D2BlzArray<int, 6> aAuraStatIds;                 // +0x10
    D2BlzArray<unsigned int, 6> aAuraStatValues;     // +0x28
};

typedef int (*DamageFinderCallback)(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int sub_00000001402141E0(unsigned char nDataSet);   // 0x00000001402141E0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
bool sub_0000000140432C40(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140432C40
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, const D2WarlockDamagePayload* pPayload, int nFlags, const char* szFile, int nLine);   // 0x00000001404327D0
int sub_0000000140559250(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);   // 0x0000000140559250

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x0000000140556F70
int SKILLS_SrvDo006_InnerSight_SlowMissiles(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 514 "D2Game\\src\\Skills\\SkillAma.cpp"
    D2_ASSERT(pSkillsTxtRecord->wAuraTargetState >= 0 && pSkillsTxtRecord->wAuraTargetState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount));
    if (pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount))
    {
        return 0;
    }

#line 519 "D2Game\\src\\Skills\\SkillAma.cpp"
    D2_ASSERT(pSkillsTxtRecord->n74 >= 0 && pSkillsTxtRecord->n74 < sub_00000001402141E0(pGame->nDataSet));
    if (pSkillsTxtRecord->n74 < 0 || pSkillsTxtRecord->n74 >= sub_00000001402141E0(pGame->nDataSet))
    {
        return 0;
    }

    D2SrvDo06Strc args;
    args.nSkillId = nSkillId;
    args.nSkillLevel = nSkillLevel;
    args.nDuration = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    args.nAuraTargetState = pSkillsTxtRecord->wAuraTargetState;
    for (int i = 0; i < 6; ++i)
    {
        const int nStatId = pSkillsTxtRecord->aAuraStatIds74[i];
        args.aAuraStatIds[i] = nStatId;
        const int nValue = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
        args.aAuraStatValues[i] = nValue;
    }

    const int nRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    if (!sub_0000000140432C40(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel))
    {
        SKILLS_IterateAuraTargets(pGame, pUnit, 0, 0, nRange, pSkillsTxtRecord->dwAuraFilter, sub_0000000140559250, reinterpret_cast<const D2WarlockDamagePayload*>(&args), 1, "D2Game\\src\\Skills\\SkillAma.cpp", 540);
    }

    return 1;
}
