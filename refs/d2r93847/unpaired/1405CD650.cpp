// 0x00000001405CD650  Source/D2Game/Ai/AiThink4.cpp
// Based on Iblis-Codex AITHINK_InitializeShadowMasterAttackSkills (Source/D2Game/AI/AITHINK4.CPP): a shadow's skill
// level (AI param 2) follows its owner's level in the skill named by monstats AI param 7, and the shadow attacks with
// the normal attack (assigned when missing) on both hands.
struct D2GameStrc;
struct D2UnitStrc;
struct D2SkillStrc;

struct D2AiControlStrc
{
    char _unk0x00[0x44];
    int dwAiParam[3];                                // +0x44
};

struct D2MonStatsTxt
{
    char _unk0x00[0xBA];
    short wAiParam7;                                 // +0xBA  (1.14d wAiParam[7][0])
};

struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;                     // +0x00
    char _unk0x08[0x20];
    D2MonStatsTxt* pMonstatsTxt;                     // +0x28
};

D2UnitStrc* sub_00000001404A53C0(D2UnitStrc* pMonster); // 0x00000001404A53C0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2SkillStrc* sub_000000014033DD40(D2UnitStrc* pUnit, int nSkillId, int nArg);   // 0x000000014033DD40
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue, int nUnused);   // 0x000000014033D1E0
// iblis: differs an int flag here: this caller sets it with lea r8d,[r9+1] (a byte parameter gives mov r8b,1)
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033DCD0
// iblis: differs declared with an unsigned GUID: with int the compiler derives -1 from the zero skill id (lea r8d,[rdx-1]); the original loads it (mov r8d,-1)
void sub_000000014033EFB0(D2UnitStrc* pUnit, int nSkillId, int nArg1, int nArg2, const char* szFile, int nLine);   // 0x000000014033EFB0
void sub_000000014033EC70(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033EC70
void SKILLS_SetRightActiveSkill(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033EF10
// iblis: differs declared with an unsigned GUID: with int the compiler derives -1 from the zero skill id (lea r8d,[rdx-1]); the original loads it (mov r8d,-1)

// 0x00000001405CD650
void AITHINK_InitializeShadowMasterAttackSkills(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    pAiControl->dwAiParam[2] = 1;

    D2UnitStrc* pOwner = sub_00000001404A53C0(pUnit);
    if (!pOwner || UNITS_GetUnitType(pOwner) != 0)
    {
        return;
    }

    D2SkillStrc* pSkill = sub_000000014033DD40(pOwner, pAiTickParam->pMonstatsTxt->wAiParam7, 0);
    if (pSkill)
    {
        pAiControl->dwAiParam[2] = sub_000000014033D1E0_GetSkillLevel(pOwner, pSkill, 1, 0);
    }

    if (!SKILLS_GetSkillById(pUnit, 0, -1))
    {
#line 3225 "D2Game\\src\\Ai\\AiThink4.cpp"
        sub_000000014033EFB0(pUnit, 0, 1, 0, __FILE__, __LINE__);
    }

    sub_000000014033EC70(pUnit, 0, -1);
    SKILLS_SetRightActiveSkill(pUnit, 0, -1);
}
