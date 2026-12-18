struct D2UnitStrc;
struct D2MonStatsTxt
{
    unsigned char pad0000[0x1C4];
    short nSkills[8];
};
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId); // 0x00000001400976E0

// 0x0000000140596CA0
int AI_MonsterHasConfiguredSkill(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return 0;
#line 1735 "D2Game\\src\\Ai\\AiUtil.cpp"
    const int nClass = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pRecord = DATATBLS_GetMonStatsTxtRecord(nDataSet, nClass);
    if (!pRecord)
        return 0;
    for (long long i = 0; i < 8; ++i)
    {
        if (pRecord->nSkills[i] == nSkillId)
            return 1;
    }
    return 0;
}
