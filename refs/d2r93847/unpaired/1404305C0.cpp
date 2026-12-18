// Based on Iblis-Codex SKILLS_SrvDo004_Unsummon (Source/D2Game/SKILLS/Skills.cpp) and D2MOO (MIT).
// D2R unsummons the targeted pet through the pet list (0x1404FFD30) instead of killing the unit itself.

struct D2GameStrc;
struct D2UnitStrc;

struct D2SkillStrc
{
    unsigned char pad0x00[0x30];
    int nTargetGUID;                                 // +0x30
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
void sub_00000001404FFD30(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetId, int nValue);   // 0x00000001404FFD30

// 0x00000001404305C0
int SKILLS_SrvDo004_Unsummon(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    sub_00000001404FFD30(pGame, pUnit, pSkill->nTargetGUID, 1);
    return 1;
}
