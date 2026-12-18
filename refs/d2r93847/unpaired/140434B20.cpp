// Adapted from Iblis-Codex SKILLS_StunMonster (1.14d, Source/D2Game/Skills/Skills.cpp) and D2MOO (MIT).
struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x000[0x170];
    int dwGameFrame;                                 // +0x170
};

struct D2MonsterModeEvent
{
    void* _unk0x00[2];
    D2UnitStrc* pOwner;                              // +0x10
    void* _unk0x18[3];
};

typedef void(*StatListRemoveCallback)(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);

void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
void STATLIST_SetState(D2StatListStrc* pStatList, int nState);   // 0x00000001402F72F0
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfStatRemove);   // 0x00000001402F7A50
void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame);   // 0x00000001402F7AB0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_000000014034DC80(D2UnitStrc* pUnit, int bUpdate); // 0x000000014034DC80
bool sub_000000014038E870(D2UnitStrc* pUnit, unsigned int nFlag);   // 0x000000014038E870
struct D2MonStatsTxt;
int MONSTERS_GetBossFlag(const D2MonStatsTxt* pMonStatsTxtRecord, D2UnitStrc* pUnit);   // 0x00000001403AEFF0
void sub_0000000140436240(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList); // 0x0000000140436240
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent); // 0x00000001404471E0
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

// 0x0000000140434B20
void SKILLS_StunMonster(D2GameStrc* pGame, D2UnitStrc* pUnused, D2UnitStrc* pUnit, int nDelay)
{
    if (STATES_CheckState(pUnit, 54))
    {
        return;
    }

    if (UNITS_GetUnitType(pUnit) == 1 && !sub_000000014038E870(pUnit, 8) && !MONSTERS_GetBossFlag(nullptr, pUnit))
    {
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nDelay);
        const int nFrame = pGame->dwGameFrame;
        if (!pStatList)
        {
            const int nExpireFrame = nFrame + 100;
            const int nUnitGUID = UNITS_GetUnitId(pUnit, "D2Game\\src\\Skills\\Skills.cpp", 5147);
            const int nUnitType = UNITS_GetUnitType(pUnit);
            pStatList = STATLIST_AllocStatList(2, nExpireFrame, nUnitType, nUnitGUID);
            if (pStatList)
            {
                EVENT_SetEvent(pGame, pUnit, 12, nExpireFrame, 0, 0, 0);
                STATLIST_SetState(pStatList, 21);
                STATLIST_SetStatRemoveCallback(pStatList, sub_0000000140436240);
                STATLIST_MergeStatLists(pUnit, pStatList, 1);
                STATES_ToggleState(pUnit, 21, 1);
            }
        }
        else
        {
            const int nExpireFrame = nFrame + nDelay;
            STATLIST_SetExpireFrame(pStatList, nExpireFrame);
            EVENT_SetEvent(pGame, pUnit, 12, nExpireFrame, 0, 0, 0);
        }

        D2MonsterModeEvent tModeChange;
        sub_00000001404471E0_InitModeEvent(pUnit, 1, &tModeChange);
        sub_00000001404475C0_SetMode(pGame, &tModeChange, 1);
        sub_000000014034DC80(pUnit, 0);
    }
}
