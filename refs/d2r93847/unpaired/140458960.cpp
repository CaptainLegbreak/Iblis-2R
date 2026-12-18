// 0x0000000140458960  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo10_BlizzardCenter (1.14d 0x005AEA60). D2R's create-missiles helper
// (0x140467830) takes the missile second and the sub-missile after the count. The 1.14d null-record bug
// (`!pRecord && pRecord->...`) survives: the original reads +0x3A of a null record.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x000[0x190];
    int dwCalc;                                      // +0x190
    int dwCalc194;                                   // +0x194
};

struct D2MissilesTxt
{
    char _unk0x00[0x3A];
    short wSubMissile[3];                            // +0x3A
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
void sub_0000000140467830(D2GameStrc* pGame, D2UnitStrc* pMissile, int nRange, int nCount, int nMissileId, int nFlags);   // 0x0000000140467830
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x0000000140458960
int sub_0000000140458960(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 1762 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pRecord && pRecord->wSubMissile[0] < 0)
    {
        return 2;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 2;
    }

    const int nLevel = sub_00000001403BB470(pMissile);
    const int nCalc0 = pSkillsTxtRecord->dwCalc;
    D2UnitStrc* pOwner0 = SUNIT_GetOwner(pGame, pMissile);
    const int nRange = sub_00000001403B5160(pGame->nDataSet, pOwner0, nCalc0, nSkillId, nLevel);
    const int nCalc1 = pSkillsTxtRecord->dwCalc194;
    D2UnitStrc* pOwner1 = SUNIT_GetOwner(pGame, pMissile);
    const int nRate = sub_00000001403B5160(pGame->nDataSet, pOwner1, nCalc1, nSkillId, nLevel);
    sub_0000000140467830(pGame, pMissile, nRange, nRate, pRecord->wSubMissile[0], 5);
    return sub_0000000140463100(pGame, pMissile);
}
