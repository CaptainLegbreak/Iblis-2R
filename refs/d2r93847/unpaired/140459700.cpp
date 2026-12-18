// 0x0000000140459700  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo17_CairnStones (1.14d 0x005AF240). D2R evaluates the missile's range
// formula (Missiles.txt +0xBC) instead of reading wRange, and its create-missiles helper takes the missile second.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x3A];
    short wSubMissile[3];                            // +0x3A
    char _unk0x40[0x1C];
    int nSubMissileFrame[3];                         // +0x5C
    int n68;                                         // +0x68
    int n6C;                                         // +0x6C
    char _unk0x70[0x4C];
    unsigned int nRangeCalc;                         // +0xBC
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int MISSILE_GetFramesLeft(const D2UnitStrc* pMissile);   // 0x00000001403BB1E0
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int MISSILE_EvaluateMissileFormula(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nSkillLevel);   // 0x00000001403B4A90
void sub_0000000140467830(D2GameStrc* pGame, D2UnitStrc* pMissile, int nRange, int nCount, int nMissileId, int nFlags);   // 0x0000000140467830
unsigned char sub_00000001403BC110(D2UnitStrc* pMissile);   // 0x00000001403BC110
void sub_00000001404648D0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nLevelId);   // 0x00000001404648D0
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x0000000140459700
int sub_0000000140459700(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2138 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pRecord)
    {
        return 2;
    }

    const int nRemaining = MISSILE_GetFramesLeft(pMissile);
    const int nLevel = sub_00000001403BB470(pMissile);
#line 2144 "D2Game\\src\\Missiles\\MissMode.cpp"
    const int nMissileId = UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__);
    const unsigned int nCalc = pRecord->nRangeCalc;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    const int nRange = MISSILE_EvaluateMissileFormula(pGame->nDataSet, pMissile, pOwner, nCalc, nMissileId, nLevel);
    if (pRecord->wSubMissile[0] > 0 && nRemaining < nRange - pRecord->nSubMissileFrame[0] && nRemaining > pRecord->nSubMissileFrame[0])
    {
        sub_0000000140467830(pGame, pMissile, pRecord->nSubMissileFrame[2], pRecord->nSubMissileFrame[1], pRecord->wSubMissile[0], 5);
    }

    if (pRecord->n68 >= 0 && !sub_00000001403BC110(pMissile) && nRemaining <= pRecord->n6C + pRecord->nSubMissileFrame[0])
    {
        sub_00000001404648D0(pGame, pMissile, pRecord->n68);
    }

    return sub_0000000140463100(pGame, pMissile);
}
