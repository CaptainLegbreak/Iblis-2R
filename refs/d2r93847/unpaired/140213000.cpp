// 0x0000000140213000  Source/D2Client/Skills/Skills.cpp
// D2R-only client skill function (cltdo 106, used by Bind Demon): with a skill target, plays the skill's
// overlay (+0x162, through 0x140150280) and sound (+0x164) unless the caster is already in state 216; then
// renews that state's stat list (8 / 7 frames) or gives the caster a new one (flags 2, 20 frames, with the
// 0x1401C9400 remove callback) and turns the state on.

struct D2UnitStrc;
struct D2StatListStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x162];
    short wOverlay162;                               // +0x162
    short wSound164;                                 // +0x164
};

using StatListRemoveCallback = void (*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*);

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2UnitStrc* sub_000000014009A570_GetSkillTarget(D2UnitStrc* pUnit);   // 0x000000014009A570
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int sub_0000000140214160(unsigned char nTableSet);   // 0x0000000140214160
void sub_0000000140150280(D2UnitStrc* pUnit, int nOverlay, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5);   // 0x0000000140150280
void sub_00000001401A0780(int nValue, int a2, int a3, int a4, bool a5);   // 0x00000001401A0780
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
void sub_00000001401C9400(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x00000001401C9400
void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfStatRemove);   // 0x00000001402F7A50
void STATLIST_SetState(D2StatListStrc* list, int state);   // 0x00000001402F72F0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_000000014034D990(D2UnitStrc* pUnit, int nParam);   // 0x000000014034D990
void UNITS_SetFrameCount(D2UnitStrc* pUnit, int nFrames);   // 0x000000014034D8C0
void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame);   // 0x00000001402F7AB0

// 0x0000000140213000
int sub_0000000140213000(D2UnitStrc* pUnit, int nSkillId)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord || !sub_000000014009A570_GetSkillTarget(pUnit))
    {
        return 0;
    }

    if (!STATES_CheckState(pUnit, 216))
    {
        if (pSkillsTxtRecord->wOverlay162 > 0 && pSkillsTxtRecord->wOverlay162 < sub_0000000140214160(nDataSet))
        {
            sub_0000000140150280(pUnit, pSkillsTxtRecord->wOverlay162, 2, 0, 0, 0, 0);
        }

        const short nSound = pSkillsTxtRecord->wSound164;
        if (nSound > 0)
        {
            sub_00000001401A0780(nSound, 0, 0, 0, false);
        }
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 216);
    if (!pStatList)
    {
#line 3239 "D2Client\\src\\Skills\\Skills.cpp"
        const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
        const int nUnitType = UNITS_GetUnitType(pUnit);
        pStatList = STATLIST_AllocStatList(2, 20, nUnitType, nUnitId);
        if (!pStatList)
        {
            return 0;
        }

        STATLIST_MergeStatLists(pUnit, pStatList, 1);
        STATLIST_SetStatRemoveCallback(pStatList, sub_00000001401C9400);
        STATLIST_SetState(pStatList, 216);
        STATES_ToggleState(pUnit, 216, 1);
        return 1;
    }

    sub_000000014034D990(pUnit, 8);
    UNITS_SetFrameCount(pUnit, 7);
    STATLIST_SetExpireFrame(pStatList, 7);
    return 1;
}
