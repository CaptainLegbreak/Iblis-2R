// 0x0000000140567E80  D2Game\src\Skills\SkillBar.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo009_Frenzy (1.14d 0x005D8E00). D2R counts the swings in the used skill (+0x28),
// steps its own frame counter (+0x24) by the unit's animation speed, re-picks the target after the first swing, and
// applies the frenzy stats only when the damage helper (0x140568010) reports a hit.
struct D2GameStrc;
struct D2AnimSeqTxt;

struct D2UnitStrc
{
    char _unk0x00[0x40];
    D2AnimSeqTxt* pAnimSeq;                          // +0x40
    char _unk0x48[0xC];
    unsigned int dwSeqSpeed;                         // +0x54
    char _unk0x58[0x10];
    short nAnimationSpeed;                           // +0x68
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_000000014033AD00(const D2UnitStrc* pUnit, int nFrame);   // 0x000000014033AD00
void sub_000000014043AC90(int nFrame, int nSpeed, int* pFrame);   // 0x000000014043AC90
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_00000001402153E0(D2UnitStrc* pUnit);   // 0x00000001402153E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2UnitStrc* sub_00000001404331D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001404331D0
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
void sub_000000014042BDE0(D2GameStrc*, D2UnitStrc*);   // 0x000000014042BDE0
void sub_000000014042BCB0(D2GameStrc*, D2UnitStrc*);   // 0x000000014042BCB0
int sub_0000000140568010(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel);   // 0x0000000140568010
void sub_0000000140566D60(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, D2SkillStrc* pSkill);   // 0x0000000140566D60

// 0x0000000140567E80
int sub_0000000140567E80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nCurrent = pSkill->nParam1 >> 8;
    ++pSkill->nParam2;
    const int nFrame = sub_000000014033AD00(pUnit, nCurrent);
    sub_000000014043AC90(nFrame, pUnit->pAnimSeq ? pUnit->dwSeqSpeed : pUnit->nAnimationSpeed, &pSkill->nParam1);
    if (sub_000000014033AD00(pUnit, nFrame) <= nFrame)
    {
        UNITS_SetUnitFlag40(pUnit, 1);
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (pSkill->nParam2 != 1 || !pTarget)
    {
        const int nAuraRange = sub_00000001402153E0(pUnit);
#line 985 "D2Game\\src\\Skills\\SkillBar.cpp"
        const int nTargetGUID = pTarget ? UNITS_GetUnitId(pTarget, __FILE__, __LINE__) : -1;
        pTarget = sub_00000001404331D0(pGame, pUnit, 0, 0, nAuraRange, 0x100003, nTargetGUID, nullptr);
        if (!pTarget)
        {
            return 0;
        }
    }

    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    sub_000000014042BDE0(pGame, pUnit);
    sub_000000014042BCB0(pGame, pUnit);
    if (sub_0000000140568010(pGame, pUnit, pTarget, nSkillId, nSkillLevel))
    {
        sub_0000000140566D60(pGame, pUnit, nSkillId, nSkillLevel, pSkill);
    }

    return 1;
}
