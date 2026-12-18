// 0x0000000140217C40  Source/D2Client/Skills/Skills.cpp
// Based on Iblis-Codex SKILLS_HandleMoveSkillEnd (Source/D2Client/SKILLS/Skills.cpp): when the move state ends, ends the
// used skill's movement by its server function (67, 76, or 77/78). D2R passes the data set first and hands 76 a third
// argument.
struct D2UnitStrc;
struct D2SkillStrc;

struct D2SkillsTxt
{
    unsigned char pad0x00[0x4E];
    short wSrvDoFunc;                                // +0x4E
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int SKILLS_GetFlags(D2SkillStrc* pSkill); // 0x000000014033CC00
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs this caller passes the file and line (rdx, r8d) of the 1.14d getter; the verified body does not read them
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
void sub_000000014022CF00(D2UnitStrc* pUnit, int nSkillId);   // 0x000000014022CF00
void sub_000000014022E7C0(D2UnitStrc* pUnit);   // 0x000000014022E7C0
void sub_0000000140230EF0(D2UnitStrc* pUnit, int nSkillId, int nArg);   // 0x0000000140230EF0

// 0x0000000140217C40
void SKILLS_HandleMoveSkillEnd(unsigned char nDataSet, D2UnitStrc* pUnit)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
        return;
    if (STATES_CheckState(pUnit, 18))
        return;
    if (SKILLS_GetFlags(pSkill) & 2)
        return;
#line 2791 "D2Client\\src\\Skills\\Skills.cpp"
    const int nSkillId = sub_000000014033E080(pSkill, __FILE__, __LINE__);
    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxt)
        return;
    switch (pSkillsTxt->wSrvDoFunc)
    {
    case 67:
        sub_000000014022CF00(pUnit, nSkillId);
        break;
    case 77:
    case 78:
        sub_000000014022E7C0(pUnit);
        break;
    case 76:
        sub_0000000140230EF0(pUnit, nSkillId, 0);
        break;
    }
}
