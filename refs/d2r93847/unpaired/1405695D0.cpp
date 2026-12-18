// 0x00000001405695D0  D2Game\src\Skills\SkillBar.cpp  (D2R)
// D2R's srvst for Conversion/Bash/Stun/Concentrate/Bear Smite (Iblis-Codex SKILLS_SrvSt32_..., 1.14d): the whole
// melee check is now the shared attack helper 0x140567070, given the skill's hit class (+0x24D, 0x80 when unset).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x000[0x24D];
    unsigned char nHitClass;                         // +0x24D
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_0000000140567070(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, const D2SkillsTxt*, int, int, int, unsigned char, bool);  // 0x0000000140567070
// iblis: differs this caller returns the helper's result (eax), so it returns int, not void

// 0x00000001405695D0
int sub_00000001405695D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    return sub_0000000140567070(pGame, pUnit, pTarget, pSkillsTxtRecord, nSkillId, nSkillLevel, 0, pSkillsTxtRecord->nHitClass ? pSkillsTxtRecord->nHitClass : 0x80, true);
}
