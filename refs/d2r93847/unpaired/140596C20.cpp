struct D2UnitStrc;
struct D2MonStatsTxt
{
    unsigned char pad0000[0x89];
    unsigned char nThreat;
};
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId); // 0x00000001400976E0

// 0x0000000140596C20
int AIUTIL_GetThreatScore(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        switch (UNITS_GetUnitType(pUnit))
        {
        case 0:
            return 14;
        case 1:
        {
#line 545 "D2Game\\src\\Ai\\AiUtil.cpp"
            const int nClass = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
            const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
            const auto* pRecord = DATATBLS_GetMonStatsTxtRecord(nDataSet, nClass);
            if (pRecord)
                return pRecord->nThreat;
            break;
        }
        }
    }
    return 0;
}
