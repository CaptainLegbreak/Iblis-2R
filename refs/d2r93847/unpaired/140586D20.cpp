// Adapted from Iblis-Codex SKILLS_SrvDo133_Impregnate and SKILLS_CanImpregnateTarget (1.14d 0x005D2140, inlined
// here), Source/D2Game/SKILLS/SkillAss.cpp; D2MOO names. The state 110 (pregnant) params use the
// StateListParams layout the verified callers of 0x140433D20 prove.
struct D2UnitStrc;
struct D2StatListStrc;
struct D2SkillsTxt;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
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
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
int sub_00000001401A2D90(D2UnitStrc* pUnit);   // 0x00000001401A2D90
short sub_0000000140105470(unsigned char nDataSet, int nMonsterId);   // 0x0000000140105470
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x00000001402F4190
D2StatListStrc* sub_0000000140433D20(StateListParams*); // 0x0000000140433D20
void sub_0000000140587EB0(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140587EB0

static __forceinline int SKILLS_CanImpregnateTarget(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (!pTarget || UNITS_GetUnitType(pTarget) != 1 || sub_000000014034C2C0(pTarget))
    {
        return 0;
    }

    const int nMonsterId = sub_00000001401A2D90(pTarget);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    switch (sub_0000000140105470(nDataSet, nMonsterId))
    {
    case 546:
    case 551:
        return 0;
    }

    if (STATES_CheckState(pTarget, 110))
    {
        return 0;
    }

    if (STATLIST_GetUnitAlignment(pTarget) == 2)
    {
        return 0;
    }

    return 1;
}

// 0x0000000140586D20
int SKILLS_SrvDo133_Impregnate(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!SKILLS_CanImpregnateTarget(pUnit, pTarget))
    {
        return 0;
    }

    StateListParams tParams = {};
    tParams.pCaster = pUnit;
    tParams.pTarget = pTarget;
    tParams.nSkillId = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nExpireFrame = -1;
    tParams.nState = 110;
    tParams.pCallback = (void*)sub_0000000140587EB0;
    sub_0000000140433D20(&tParams);
    return 1;
}
