// SKILLS_ApplyStateEffect: creates (or refreshes) the timed state stat list a skill puts on its target.
// Body from Iblis-Codex's SKILLS_ApplyStateEffect (1.14d 0x0056E970, D2Game/SKILLS/Skills.cpp); D2R takes the data
// set from the caster, reads the monster records through the CmnAccess accessors (as in the verified 0x1405682E0)
// and passes the data set to the stat-list calls.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

using StateRemovalCallback = void (*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*);

struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                                 // +0x170
};

struct StateListParams
{
    D2UnitStrc* pCaster;                             // +0x00
    D2UnitStrc* pTarget;                             // +0x08
    int nSkillId;                                    // +0x10
    int nSkillLevel;                                 // +0x14
    int nDuration;                                   // +0x18
    int nExpireFrame;                                // +0x1C (nStat in Iblis-Codex)
    int nFlags;                                      // +0x20 (nStatValue in Iblis-Codex)
    int nState;                                      // +0x24
    StateRemovalCallback pCallback;                  // +0x28
};

struct D2StatesTxt
{
    char _unk0x00[0x10];
    unsigned char nStateFlags[4];                    // +0x10
};

struct D2MonStatsTxt
{
    char _unk0x00[0x3D];
    unsigned char nFlags3D;                          // +0x3D
    char _unk0x3E[0xE];
    short nMonStats2Id;                              // +0x4C
    unsigned char pad004E[0x1FC - 0x4E];
};

struct D2MonStats2Txt
{
    unsigned char pad0000[0x4];
    unsigned char nFlags[4];                         // +0x04
    unsigned char pad0008[0x128 - 0x8];
};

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

template<class Row> struct TxtVector
{
    const Row* pData;                                // +0x00
    Size nSize;                                      // +0x08

    __forceinline const Row& operator[](Size n) const
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
};

struct D2DataTables
{
    unsigned char pad0000[0xF58];
    TxtVector<D2MonStatsTxt> tMonStats;              // +0xF58
    unsigned char pad0F68[0x30];
    TxtVector<D2MonStats2Txt> tMonStats2;            // +0xF98
};

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
const D2StatesTxt* sub_000000014021B0C0(unsigned char nDataSet, int nState);   // 0x000000014021B0C0
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int sub_0000000140335A40(unsigned char nDataSet, int nState);   // 0x0000000140335A40
int sub_0000000140335860(unsigned char nDataSet, int nState);   // 0x0000000140335860
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
D2StatListStrc* sub_00000001402F5810(D2UnitStrc* pUnit, int nFlag);   // 0x00000001402F5810
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int sub_00000001402F6E40(D2StatListStrc* pStatList);   // 0x00000001402F6E40
int sub_00000001402F56A0(D2StatListStrc* pStatList);   // 0x00000001402F56A0
int sub_00000001402F56E0(D2StatListStrc* pStatList);   // 0x00000001402F56E0
void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame);   // 0x00000001402F7AB0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
int sub_00000001402F7920_Forward(D2UnitStrc* pUnit, void* pArg);   // 0x00000001402F7920
void sub_00000001402F4180(unsigned char nDataFlag, D2StatListStrc* pStatList);   // 0x00000001402F4180
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_SetState(D2StatListStrc* pStatList, int nState);   // 0x00000001402F72F0
void sub_00000001402F79B0(D2StatListStrc* pStatList, int nSkillId);   // 0x00000001402F79B0
void sub_00000001402F7A00(D2StatListStrc* pStatList, int nSkillLevel);   // 0x00000001402F7A00
void STATLIST_SetStatIfListIsValid(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7C00
// iblis: differs the callers pass the data set in rcx and the list in rdx (0x140433D20, 0x14051DE30); the definition's first bytes are D2RLoader's hook
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StateRemovalCallback pfCallback);   // 0x00000001402F7A50
void sub_0000000140436240(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140436240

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

inline const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char nDataSet, int nId)
{
    const D2DataTables* pTables = DATATBLS_GetDataTables(nDataSet);
#line 154 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nId >= 0 && static_cast<Size>(nId) < pTables->tMonStats2.nSize);
    if (nId < 0 || static_cast<Size>(nId) >= pTables->tMonStats2.nSize)
    {
        return nullptr;
    }

    const TxtVector<D2MonStats2Txt>& tMonStats2 = pTables->tMonStats2;
    return &tMonStats2[nId];
}

inline const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecordFromMonsterId(unsigned char nDataSet, int nMonsterId)
{
    const D2DataTables* pTables = DATATBLS_GetDataTables(nDataSet);
#line 169 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nMonsterId >= 0 && static_cast<Size>(nMonsterId) < pTables->tMonStats.nSize);
    if (nMonsterId < 0 || static_cast<Size>(nMonsterId) >= pTables->tMonStats.nSize)
    {
        return nullptr;
    }

    const int nMonStats2Id = pTables->tMonStats[nMonsterId].nMonStats2Id;
    return DATATBLS_GetMonStats2TxtRecord(nDataSet, nMonStats2Id);
}

// 0x0000000140433D20
D2StatListStrc* SKILLS_ApplyStateEffect(StateListParams* pParams)
{
    D2UnitStrc* pTarget = pParams->pTarget;
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pTarget);
    const int nState = pParams->nState;
    const unsigned char nDataSet = UNITS_GetDataSet(pParams->pCaster);
    const D2StatesTxt* pStatesTxtRecord = sub_000000014021B0C0(nDataSet, nState);
    if (!pStatesTxtRecord)
        return nullptr;

    if (UNITS_GetUnitType(pTarget) == 1)
    {
#line 1431 "D2Game\\src\\Skills\\Skills.cpp"
        const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(nDataSet, UNITS_GetUnitClassId(pTarget, __FILE__, __LINE__));
        if (!pMonStatsTxtRecord || (pMonStatsTxtRecord->nFlags3D & gdwBitMasks[0]))
            return nullptr;

#line 1436 "D2Game\\src\\Skills\\Skills.cpp"
        const D2MonStats2Txt* pMonStats2TxtRecord = DATATBLS_GetMonStats2TxtRecordFromMonsterId(nDataSet, UNITS_GetUnitClassId(pTarget, __FILE__, __LINE__));
        if (!pMonStats2TxtRecord || !(pMonStats2TxtRecord->nFlags[1] & gdwBitMasks[1]))
            return nullptr;
    }

    const int bCurse = sub_0000000140335A40(nDataSet, nState);
    if (bCurse)
    {
        const int nResistance = STATLIST_UnitGetStatValue(pTarget, 109, 0);
        if (nResistance >= 100)
            return nullptr;

        if (nResistance)
        {
            const int nDuration = pParams->nDuration;
            pParams->nDuration = nDuration - DATATBLS_ApplyRatio(nDuration, nResistance, 100);
        }

        if (STATES_CheckState(pTarget, 57))
            return nullptr;
    }

    unsigned int nFlags = 0;
    D2StatListStrc* pStatList;
    if (bCurse)
    {
        nFlags = 0x20;
        pStatList = sub_00000001402F5810(pTarget, 0x20);
    }
    else
    {
        pStatList = STATLIST_GetStatListFromUnitAndState(pTarget, nState);
    }

    if (pStatList)
    {
        if (sub_00000001402F6E40(pStatList) == pParams->nState && pParams->nSkillId == sub_00000001402F56A0(pStatList))
        {
            const int nSkillLevel = sub_00000001402F56E0(pStatList);
            if (pParams->nSkillLevel == nSkillLevel)
            {
                if (pParams->nDuration)
                {
                    const int nExpireFrame = pGame->dwGameFrame + pParams->nDuration;
                    STATLIST_SetExpireFrame(pStatList, nExpireFrame);
                    EVENT_SetEvent(pGame, pTarget, 12, nExpireFrame, 0, 0, 0);
                }
                return pStatList;
            }

            if (pParams->nSkillLevel < nSkillLevel)
                return nullptr;
        }

        sub_00000001402F7920_Forward(pTarget, pStatList);
        sub_00000001402F4180(nDataSet, pStatList);
    }

    UNITROOM_RefreshUnit(pTarget);
    STATES_ToggleState(pTarget, nState, 1);

    int nExpireFrame = 0;
    if (pParams->nDuration)
    {
        nExpireFrame = pGame->dwGameFrame + pParams->nDuration;
        nFlags |= 2;
        EVENT_SetEvent(pGame, pParams->pTarget, 12, nExpireFrame, 0, 0, 0);
    }

    if (sub_0000000140335860(nDataSet, nState))
        nFlags |= 0x800;

    if (pStatesTxtRecord->nStateFlags[0] & gdwBitMasks[1])
        nFlags |= 8;

#line 1528 "D2Game\\src\\Skills\\Skills.cpp"
    const int nUnitId = UNITS_GetUnitId(pParams->pCaster, __FILE__, __LINE__);
    const int nUnitType = UNITS_GetUnitType(pParams->pCaster);
    pStatList = STATLIST_AllocStatList(nFlags, nExpireFrame, nUnitType, nUnitId);
    STATLIST_SetState(pStatList, nState);
    sub_00000001402F79B0(pStatList, pParams->nSkillId);
    sub_00000001402F7A00(pStatList, pParams->nSkillLevel);
    if (pParams->nExpireFrame != -1)
        STATLIST_SetStatIfListIsValid(nDataSet, pStatList, pParams->nExpireFrame, pParams->nFlags, 0);

    STATLIST_MergeStatLists(pTarget, pStatList, 1);
    StateRemovalCallback pfRemoveCallback = pParams->pCallback;
    if (!pfRemoveCallback)
        pfRemoveCallback = sub_0000000140436240;

    STATLIST_SetStatRemoveCallback(pStatList, pfRemoveCallback);
    return pStatList;
}
