// Life-stat nomenclature and ApplyRatio's arithmetic follow D2MOO (MIT).
// The Warlock event and state records use build-specific layouts.

struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad0000[0xa4];
    short aAuraEvents[4];                            // +0xA4
    short aAuraEventFunctions[4];                    // +0xAC
};

struct StateListParams
{
    D2UnitStrc* pCaster;
    D2UnitStrc* pTarget;
    int nSkillId;
    int nSkillLevel;
    unsigned char pad0018[0xc];
    int nState;
};

struct WarlockRestoreContext
{
    void* pUnknown;
    const D2SkillsTxt* pSkillsTxt;
    int nHealPercent;
    int nOverlayId;
    StateListParams tStateList;
};

int sub_0000000140214160(unsigned char nDataSet); // 0x0000000140214160
int sub_00000001402141A0(unsigned char nDataSet); // 0x00000001402141A0
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit); // 0x00000001402F4D20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F5020
void STATLIST_SetStatIfListIsValid(unsigned char nDataSet, D2StatListStrc* pList, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlayId, int nLayer); // 0x0000000140349020
int GetUnitCastId(D2UnitStrc* pUnit); // 0x000000014034B6C0
D2StatListStrc* sub_0000000140433D20(StateListParams* pParams); // 0x0000000140433D20
void sub_0000000140438470(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int bOn, int nState, const short* pEvents, const short* pFunctions, int nCount); // 0x0000000140438470
void sub_0000000140574480(D2UnitStrc* pUnit, D2StatListStrc* pList, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel); // 0x0000000140574480

static __forceinline int ApplyRatio(int nValue, int nMultiplier, int nDivisor)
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


// 0x0000000140522530
void sub_0000000140522530_HealAndApplyState(D2GameStrc* pGame, D2UnitStrc* pCaster, D2UnitStrc* pTarget, WarlockRestoreContext* pContext)
{
    if (!pTarget)
        return;
    if (!pContext)
        return;

    if (pContext->nOverlayId > 0 && pContext->nOverlayId <= sub_0000000140214160(pGame->nDataSet))
        UNITS_SetOverlay(pTarget, pContext->nOverlayId, 0);

    constexpr int nHitPointsStat = 6;
    const int nLife = STATLIST_UnitGetStatValue(pTarget, nHitPointsStat, 0);
    const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pTarget);
    const int nHeal = ApplyRatio(nMaxLife, pContext->nHealPercent, 100);
    STATLIST_SetUnitStat(pTarget, nHitPointsStat, nLife + nHeal < nMaxLife ? nLife + nHeal : nMaxLife, 0);

    StateListParams* const pState = &pContext->tStateList;
    if (pState->nState >= 0 && pState->nState < sub_00000001402141A0(pGame->nDataSet))
    {
        pState->pTarget = pTarget;
        if (D2StatListStrc* pList = sub_0000000140433D20(pState))
        {
            const int nCastId = GetUnitCastId(pCaster);
            sub_0000000140574480(pState->pCaster, pList, pContext->pSkillsTxt, pState->nSkillId, pState->nSkillLevel);
            sub_0000000140438470(pGame, pState->pCaster, pState->nSkillId, pState->nSkillLevel, nCastId, 1,
                pState->nState, pContext->pSkillsTxt->aAuraEvents, pContext->pSkillsTxt->aAuraEventFunctions, 4);
            STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x15e, pState->nSkillId, 0);
            STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x15f, pState->nSkillLevel, 0);
            STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0xca, nCastId, 0);
        }
    }
}