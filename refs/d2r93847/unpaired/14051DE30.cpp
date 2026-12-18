// Gameplay state, record fields, and stat-list terminology checked against D2MOO (MIT).
struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char pad[0x106];
    unsigned char nTableSet;
};

struct D2SkillsTxt
{
    char pad[0xa0];
    short nAuraSourceState;
    short nAuraTargetState;
    short aAuraEvents[4];
    short aAuraEventFunctions[4];
};

struct WarlockAuraContext
{
    int nUnused;
    int nSkillId;
    int nSkillLevel;
    int nDuration;
    const D2SkillsTxt* pSkill;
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

D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc*, int); // 0x00000001402F5940
int STATLIST_GetStatValue(unsigned char, D2StatListStrc*, int, unsigned short); // 0x00000001402F5DF0
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x00000001402F7C00
unsigned char UNITS_GetDataSet(D2UnitStrc*); // 0x000000014034A0E0
int UNITS_GetUnitId(D2UnitStrc*, const char*, int); // 0x000000014034A330
int GetUnitCastId(D2UnitStrc*); // 0x000000014034B6C0
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
D2StatListStrc* sub_0000000140433D20(StateListParams*); // 0x0000000140433D20
int sub_0000000140435920(unsigned char, D2StatListStrc*, int); // 0x0000000140435920
void sub_0000000140438470(D2GameStrc*, D2UnitStrc*, int, int, int, int, int, const short*, const short*, int); // 0x0000000140438470
void sub_0000000140574480(D2UnitStrc*, D2StatListStrc*, const D2SkillsTxt*, int, int); // 0x0000000140574480

// 0x000000014051DE30
void sub_000000014051DE30(D2GameStrc* pGame, D2UnitStrc* pCaster, D2UnitStrc* pTarget, const WarlockAuraContext* pContext)
{
    StateListParams tParams;
    tParams.pCaster = pCaster;
    tParams.pCallback = nullptr;
    tParams.pTarget = pTarget;
    tParams.nSkillId = pContext->nSkillId;
    tParams.nSkillLevel = pContext->nSkillLevel;
    tParams.nDuration = pContext->nDuration;
    tParams.nExpireFrame = -1;
    tParams.nFlags = 0;
    tParams.nState = pContext->pSkill->nAuraTargetState;
    D2StatListStrc* pList = sub_0000000140433D20(&tParams);
    if (!pList)
        return;

    const int nCastId = GetUnitCastId(pCaster);
    const int nAppliedCastId = sub_0000000140435920(pGame->nTableSet, pList, nCastId);
    STATLIST_SetStatIfListIsValid(pGame->nTableSet, pList, 0x15e, pContext->nSkillId, 0);
    STATLIST_SetStatIfListIsValid(pGame->nTableSet, pList, 0x15f, pContext->nSkillLevel, 0);
    STATLIST_SetStatIfListIsValid(pGame->nTableSet, pList, 0xca, nAppliedCastId, 0);
    sub_0000000140574480(pCaster, pList, pContext->pSkill, pContext->nSkillId, pContext->nSkillLevel);
    sub_0000000140438470(pGame, pTarget, pContext->nSkillId, pContext->nSkillLevel, nAppliedCastId, 1,
        pContext->pSkill->nAuraSourceState, pContext->pSkill->aAuraEvents, pContext->pSkill->aAuraEventFunctions, 4);

    const int nOwnerType = UNITS_GetUnitType(pCaster);
    STATLIST_SetStatIfListIsValid(pGame->nTableSet, pList, 0x161, nOwnerType, 0);
#line 1936 "D2Game\\src\\Skills\\SkillWar.cpp"
    const int nOwnerId = UNITS_GetUnitId(pCaster, __FILE__, __LINE__);
    STATLIST_SetStatIfListIsValid(pGame->nTableSet, pList, 0x162, nOwnerId, 0);

    D2StatListStrc* pTracked = STATLIST_GetStatListFromUnitAndState(pCaster, pContext->pSkill->nAuraSourceState);
    if (!pTracked)
        return;

    unsigned short nCount = static_cast<unsigned short>(STATLIST_GetStatValue(UNITS_GetDataSet(pCaster), pTracked, 0x54, 0));
    const int nTargetType = UNITS_GetUnitType(pTarget);
    const unsigned char nTypeDataSet = UNITS_GetDataSet(pCaster);
    STATLIST_SetStatIfListIsValid(nTypeDataSet, pTracked, 0x161, nTargetType, nCount);
#line 1899 "D2Game\\src\\Skills\\SkillWar.cpp"
    const int nTargetId = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    const unsigned char nIdDataSet = UNITS_GetDataSet(pCaster);
    STATLIST_SetStatIfListIsValid(nIdDataSet, pTracked, 0x162, nTargetId, nCount);
    ++nCount;
    STATLIST_SetStatIfListIsValid(UNITS_GetDataSet(pCaster), pTracked, 0x54, nCount, 0);
}

