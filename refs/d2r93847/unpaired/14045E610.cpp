// 0x000000014045E610  Source/D2Game/Missiles/MissMode.cpp
// Server missile hit function 16 (Iblis-Codex MISSMODE_SrvHit16_SpiderGoo_VinesTrail_VinesWither): puts the
// skill's aura target state on the unit hit for the skill's fourth calc of frames (at least 5). Adapted from
// Iblis-Codex, including its habit of applying the aura stats to the list it looked up.
struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillsTxt
{
    char _unk0x00[0x80];
    int dwAuraLenCalc;                               // +0x80
    char _unk0x84[0x1E];
    short nAuraTargetState;                          // +0xA2
    char _unk0xA4[0xEC];
    int dwCalc[4];                                   // +0x190
};

typedef void (*StatListRemoveCallback)(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);

int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_SetState(D2StatListStrc* list, int state);   // 0x00000001402F72F0
void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfStatRemove);   // 0x00000001402F7A50
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_0000000140574480(D2UnitStrc*, D2StatListStrc*, const D2SkillsTxt*, int, int);   // 0x0000000140574480
void sub_00000001403355A0(D2UnitStrc*, int, int);   // 0x00000001403355A0
void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame);   // 0x00000001402F7AB0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void sub_0000000140436240(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140436240

// 0x000000014045E610
int MISSMODE_SrvHit16_SpiderGoo_VinesTrail_VinesWither(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nLevel = sub_00000001403BB470(pMissile);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 1;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 1;
    }

    if (!pUnit)
    {
        return 0;
    }

    if (pSkillsTxtRecord->nAuraTargetState < 0 || pSkillsTxtRecord->nAuraTargetState >= sub_00000001402141A0(pGame->nDataSet))
    {
        return 1;
    }

    int nLength = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc[3], nSkillId, nLevel);
    if (nLength < 5)
    {
        nLength = 5;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, pSkillsTxtRecord->nAuraTargetState);
    if (!pStatList)
    {
#line 4302 "D2Game\\src\\Missiles\\MissMode.cpp"
        const int nOwnerId = UNITS_GetUnitId(pOwner, __FILE__, __LINE__);
        const int nOwnerType = UNITS_GetUnitType(pOwner);
        D2StatListStrc* pNewStatList = STATLIST_AllocStatList(2, pGame->dwGameFrame + nLength, nOwnerType, nOwnerId);
        if (!pNewStatList)
        {
            return 1;
        }

        STATLIST_SetState(pNewStatList, pSkillsTxtRecord->nAuraTargetState);
        STATLIST_SetStatRemoveCallback(pNewStatList, sub_0000000140436240);
        STATLIST_MergeStatLists(pUnit, pNewStatList, 1);
        STATES_ToggleState(pUnit, pSkillsTxtRecord->nAuraTargetState, 1);
    }

    sub_0000000140574480(pUnit, pStatList, pSkillsTxtRecord, nSkillId, nLevel);
    sub_00000001403355A0(pUnit, pSkillsTxtRecord->nAuraTargetState, 1);
    STATLIST_SetExpireFrame(pStatList, pGame->dwGameFrame + nLength);
    EVENT_SetEvent(pGame, pUnit, 12, pGame->dwGameFrame + nLength, 0, 0, 0);
    return 0;
}
