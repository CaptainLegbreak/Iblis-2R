// 0x00000001405CEC80  Source/D2Game/Ai/AiThink4.cpp
// Adapted from Iblis-Codex AITHINK_InitializeShadowMaster (1.14d, Source/D2Game/Ai/AiThink4.cpp) and D2MOO (MIT):
// sets up a shadow master. Remembers its owner's level of the summoning skill, gives it Attack and every class
// skill the owner's pet check accepts, each at half the owner's level plus half the summoning level (1..24).
struct D2UnitStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2AiControlStrc
{
    char _unk0x00[0x44];
    int dwAiParam[3];                                // +0x44
};

struct D2MonStatsTxt
{
    char _unk0x00[0xBA];
    short wAiParam7;                                 // +0xBA
};

struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;                     // +0x00
    char _unk0x08[0x20];
    D2MonStatsTxt* pMonstatsTxt;                     // +0x28
};

D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc*, int, int);   // 0x000000014033DD40
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue, int nUnused);   // 0x000000014033D1E0
// iblis: differs the third argument is loaded as a full int here (lea r8d, [rdi+1]), not a byte
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033DCD0
// iblis: differs the owner GUID is an unsigned constant here: 0xFFFFFFFF is loaded outright, never derived from a neighbouring register
void sub_000000014033EFB0(D2UnitStrc* pUnit, int nSkillId, int nArg1, int nArg2, const char* szFile, int nLine);   // 0x000000014033EFB0
void SKILLS_SetLeftActiveSkill(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033EC70
void SKILLS_SetRightActiveSkill(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033EF10
// iblis: differs unsigned owner GUID, as for SKILLS_SetLeftActiveSkill
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
int sub_000000014033CB30(unsigned char nDataSet, int nClass);   // 0x000000014033CB30
int SKILLS_GetClassSkillId(unsigned char nDataSet, int nClassId, int nPosition);   // 0x000000014033DDE0
int sub_00000001405CC810(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkillId);   // 0x00000001405CC810

static __forceinline int AITHINK_GetShadowMasterSkillLevel(D2UnitStrc* pOwner, int nParam, int nSkillId)
{
    int nOwnerLevel = 1;
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pOwner, nSkillId, 0xFFFFFFFF);
    if (pSkill)
    {
        nOwnerLevel = sub_000000014033D1E0_GetSkillLevel(pOwner, pSkill, 0, 0);
    }

    const int nLevel = nOwnerLevel / 2 + nParam / 2;
    const int nLower = nLevel > 1 ? nLevel : 1;
    return nLower < 24 ? nLower : 24;
}

// 0x00000001405CEC80
void AITHINK_InitializeShadowMaster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    pAiControl->dwAiParam[0] = 0;
    pAiControl->dwAiParam[1] = 0;
    pAiControl->dwAiParam[2] = 1;
    D2UnitStrc* pOwner = AIGENERAL_GetAiOwner(pUnit);
    if (!pOwner || UNITS_GetUnitType(pOwner) != 0)
    {
        return;
    }

    D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pOwner, pAiTickParam->pMonstatsTxt->wAiParam7, 0);
    if (pSkill)
    {
        pAiControl->dwAiParam[2] = sub_000000014033D1E0_GetSkillLevel(pOwner, pSkill, 1, 0);
    }

    const int nParam = pAiControl->dwAiParam[2];
    if (!SKILLS_GetSkillById(pUnit, 0, 0xFFFFFFFF))
    {
#line 3179 "D2Game\\src\\Ai\\AiThink4.cpp"
        sub_000000014033EFB0(pUnit, 0, 1, 0, __FILE__, __LINE__);
    }

    SKILLS_SetLeftActiveSkill(pUnit, 0, 0xFFFFFFFF);
    SKILLS_SetRightActiveSkill(pUnit, 0, 0xFFFFFFFF);
#line 3184 "D2Game\\src\\Ai\\AiThink4.cpp"
    for (int i = 0; i < sub_000000014033CB30(pGame->nDataSet, UNITS_GetUnitClassId(pOwner, __FILE__, __LINE__)); ++i)
    {
#line 3186 "D2Game\\src\\Ai\\AiThink4.cpp"
        const int nClassId = UNITS_GetUnitClassId(pOwner, __FILE__, __LINE__);
        const int nSkillId = SKILLS_GetClassSkillId(pGame->nDataSet, nClassId, i);
        if (sub_00000001405CC810(pGame, pOwner, pUnit, nSkillId))
        {
            SKILLS_GetSkillById(pUnit, nSkillId, 0xFFFFFFFF);
            const int nLevel = AITHINK_GetShadowMasterSkillLevel(pOwner, nParam, nSkillId);
#line 3194 "D2Game\\src\\Ai\\AiThink4.cpp"
            sub_000000014033EFB0(pUnit, nSkillId, nLevel, 0, __FILE__, __LINE__);
        }
    }
}
