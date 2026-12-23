// Life-stat nomenclature and ApplyRatio's arithmetic follow D2MOO (MIT).
// The Warlock event and state records use build-specific layouts.

#include "D2Assert.h"

struct D2DataTables;
struct D2DataTablesSlotStrc;
struct D2GameStrc;
struct Event_1403EACC0;
struct Record;
struct StatList;
struct StatRecord;
struct Unit;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2StatListStrc;
struct D2UnitStrc;
struct StateListParams;
struct WarlockRestoreContext;

struct StateListParams
{
    D2UnitStrc* pCaster;                    // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    char unk0x18[0xC];
    int nState;                             // 0x24
};

struct WarlockRestoreContext
{
    char unk0x00[0x8];
    const D2SkillsTxt* pSkillsTxt;          // 0x08
    int nHealPercent;                       // 0x10
    int nOverlayId;                         // 0x14
    StateListParams tStateList;             // 0x18
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0xA4];
    short wAuraEvent[4];                    // 0xA4
    short wAuraEventFunc[4];                // 0xAC
};

struct D2DataTables
{
    char unk0x00[0x2D0];
    unsigned long long nStatesTxtRecordCount; // 0x2D0
    char unk0x2D8[0xF90];
    unsigned long long nOverlayTxtRecordCount; // 0x1268
};

struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    char unk0x08[0x8];
};

struct D2UnitStrc
{
    char unk0x00[0x88];
    D2StatListExStrc* stats;                // 0x88
    char unk0x90[0x9C];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x8D];
    unsigned char nDataSet;                 // 0x1BD
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
StatRecord* sub_00000001400F94C0(unsigned char nDataFlag, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nLayer_StatId, StatRecord* pItemStatCostTxtRecord);   // 0x0000000140250F10
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
D2StatListStrc* ApplyState(StateListParams* pParams);   // 0x00000001403AEF40
// iblis: differs this caller uses the list it returns, and passes its own view of the argument
void sub_0000000140466D20(Unit* pUnit, StatList* pList, Record* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140466D20
void sub_00000001403B6D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nUnused5, int nState, D2UnitStrc* pCallbackUnit, const short* pEvents, const short* pEventFunctions, int nUnused10);   // 0x00000001403B6D00
int STATLIST_SetStatValue(unsigned char nDataSet, StatList* pList, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254220

inline int ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (nDivisor == 0)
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
            return static_cast<int>(static_cast<long long>(nMultiplier) * nValue / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

inline int DATATBLS_GetOverlayTxtCount(unsigned char nVersion)
{
    if (nVersion >= 1 && nVersion <= 3)
        return static_cast<int>(g_aDataTables[nVersion].pDataTables->nOverlayTxtRecordCount);
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return 0;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListExStrc* pStatListEx = pUnit->stats;
    if (!pStatListEx)
        return 0;
    StatRecord* pItemStatCostTxtRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pItemStatCostTxtRecord)
        return 0;
    return sub_0000000140250F10(reinterpret_cast<StatList*>(pStatListEx), (nStatId << 16) + nLayer, pItemStatCostTxtRecord);
}

inline int DATATBLS_GetStatesTxtCount(unsigned char nVersion)
{
    if (nVersion >= 1 && nVersion <= 3)
        return static_cast<int>(g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount);
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return 0;
}

inline int GetUnitCastId(D2UnitStrc* pUnit)
{
    int nCastId = -1;
    if (pUnit)
        nCastId = pUnit->dwOwnerGUID;
    return nCastId;
}

// 0x0000000140455850
void sub_0000000140455850_HealAndApplyState(D2GameStrc* pGame, D2UnitStrc* pCaster, D2UnitStrc* pTarget, WarlockRestoreContext* pContext)
{
    if (!pTarget)
        return;
    if (!pContext)
        return;

    if (pContext->nOverlayId > 0 && pContext->nOverlayId <= DATATBLS_GetOverlayTxtCount(pGame->nDataSet))
        UNITS_SetOverlay(pTarget, pContext->nOverlayId);

    constexpr int nHitPointsStat = 6;
    const int nLife = STATLIST_UnitGetStatValue(pTarget, nHitPointsStat, 0);
    const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pTarget);
    const int nHeal = ApplyRatio(nMaxLife, pContext->nHealPercent, 100);
    STATLIST_SetUnitStat(pTarget, nHitPointsStat, nLife + nHeal < nMaxLife ? nLife + nHeal : nMaxLife, 0);

    StateListParams* const pState = &pContext->tStateList;
    if (pState->nState >= 0 && pState->nState < DATATBLS_GetStatesTxtCount(pGame->nDataSet))
    {
        pState->pTarget = pTarget;
        if (D2StatListStrc* pList = ApplyState(pState))
        {
            const int nCastId = GetUnitCastId(pCaster);
            sub_0000000140466D20(reinterpret_cast<Unit*>(pState->pCaster), reinterpret_cast<StatList*>(pList), reinterpret_cast<Record*>(const_cast<D2SkillsTxt*>(pContext->pSkillsTxt)), pState->nSkillId, pState->nSkillLevel);
            // arguments 5 and 10 are never read, so the link dropped them: what the original passed isn't known
            sub_00000001403B6D00(pGame, pState->pCaster, pState->nSkillId, pState->nSkillLevel, nCastId, 0,
                pState->nState, nullptr, pContext->pSkillsTxt->wAuraEvent, pContext->pSkillsTxt->wAuraEventFunc, 1);
            STATLIST_SetStatValue(pGame->nDataSet, reinterpret_cast<StatList*>(pList), 0x15e, pState->nSkillId, 0);
            STATLIST_SetStatValue(pGame->nDataSet, reinterpret_cast<StatList*>(pList), 0x15f, pState->nSkillLevel, 0);
            STATLIST_SetStatValue(pGame->nDataSet, reinterpret_cast<StatList*>(pList), 0xca, nCastId, 0);
        }
    }
}
