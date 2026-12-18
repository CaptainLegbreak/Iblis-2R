// 0x0000000140438A70  Source/D2Game/Skills/Skills.cpp
// Adapted from Iblis-Codex D2GAME_AssignSkill (1.14d, Source/D2Game/SKILLS/Skills.cpp) and D2MOO (MIT): puts a
// skill on the left or right button and tells the client. Changing the right skill ends the aura the old one
// kept up and starts the new one's.
struct D2UnitStrc;
struct D2GameStrc;
struct D2ClientStrc;
struct D2SkillStrc;
struct D2StatListStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x24];
    unsigned char nFlags24;                           // +0x24
    char _unk0x25[0x7B];
    short nAuraSourceState;                                // +0xA0
};

// The aura bit of the skill flags; the tree knows this byte of gdwBitMasks by the name its first reader gave it.
extern const unsigned char gDemonClassMask;   // 0x0000000141D996E4

int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014033DCD0
void SKILLS_SetLeftActiveSkill(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033EC70
D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* hUnit);   // 0x000000014034B400
void SKILLS_SetRightActiveSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014033EF10
int SKILLS_GetSkillInfo(const D2SkillStrc* pSkill, int* pOwnerGUID, int* pSkillId, int* pSkillLevel, int* pCharges);   // 0x000000014033CAA0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014047F080(D2ClientStrc* pClient, unsigned char nUnitType, int nUnitGUID, int bLeftSkill, unsigned short nSkillId, int nOwnerGUID);   // 0x000000014047F080
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int sub_000000014033E080(D2SkillStrc* skill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs this caller passes the file and line the getter ignores
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int sub_00000001402F7920_Forward(D2UnitStrc* pUnit, void* pArg);   // 0x00000001402F7920
void sub_00000001402F4180(unsigned char nDataFlag, D2StatListStrc* pStatList);   // 0x00000001402F4180
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, unsigned int nArg);   // 0x000000014048B890
// iblis: differs the caller loads -1 as a full 32-bit immediate (no lea from the event type), so the argument is unsigned here
void sub_000000014043B680(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId);   // 0x000000014043B680

// 0x0000000140438A70
void D2GAME_AssignSkill(D2UnitStrc* pUnit, int bLeft, int nSkillId, int nOwnerGUID)
{
    if (nSkillId == 5)
    {
        return;
    }

    if (!bLeft && STATES_CheckState(pUnit, 85))
    {
        STATES_ToggleState(pUnit, 85, 0);
    }

    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, nOwnerGUID);
    if (!pSkill)
    {
        return;
    }

    D2SkillStrc* pRightSkill = nullptr;
    if (bLeft)
    {
        SKILLS_SetLeftActiveSkill(pUnit, nSkillId, nOwnerGUID);
    }
    else
    {
        pRightSkill = UNITS_GetRightSkill(pUnit);
        SKILLS_SetRightActiveSkill(pUnit, nSkillId, nOwnerGUID);
    }

    nOwnerGUID = -1;
    SKILLS_GetSkillInfo(pSkill, &nOwnerGUID, nullptr, nullptr, nullptr);
    if (UNITS_GetUnitType(pUnit) == 0)
    {
        const int nInfoOwnerGUID = nOwnerGUID;
#line 3989 "D2Game\\src\\Skills\\Skills.cpp"
        const int nUnitGUID = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
        const int nUnitType = UNITS_GetUnitType(pUnit);
        D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
        sub_000000014047F080(pClient, nUnitType, nUnitGUID, bLeft, nSkillId, nInfoOwnerGUID);
    }

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    if (!bLeft)
    {
        if (pRightSkill)
        {
#line 3999 "D2Game\\src\\Skills\\Skills.cpp"
            const D2SkillsTxt* pRightSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, sub_000000014033E080(pRightSkill, __FILE__, __LINE__));
            if (pRightSkillsTxtRecord && pRightSkillsTxtRecord->nFlags24 & gDemonClassMask)
            {
                if (pRightSkillsTxtRecord->nAuraSourceState >= 0 || pRightSkillsTxtRecord->nAuraSourceState < sub_00000001402141A0(nDataSet))
                {
                    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, pRightSkillsTxtRecord->nAuraSourceState);
                    if (pStatList)
                    {
                        sub_00000001402F7920_Forward(pUnit, pStatList);
                        sub_00000001402F4180(nDataSet, pStatList);
                    }

                    STATES_ToggleState(pUnit, pRightSkillsTxtRecord->nAuraSourceState, 0);
                }

                EVENT_DeleteEvent(SUNIT_GetGameFromUnit(pUnit), pUnit, 8, 0xFFFFFFFF);
            }
        }

        if (SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId)->nFlags24 & gDemonClassMask)
        {
            sub_000000014043B680(SUNIT_GetGameFromUnit(pUnit), pUnit, nSkillId);
        }
    }
}
