// 0x00000001404586D0  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo08_MonBlizzCenter (1.14d 0x005AE8A0). D2R's create-missiles helper
// (0x140467830) takes the missile second and the sub-missile after the count. The 1.14d null-record bug
// (`!pRecord && pRecord->...`) survives: the original reads +0x3A of a null record.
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
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
void sub_0000000140467830(D2GameStrc* pGame, D2UnitStrc* pMissile, int nRange, int nCount, int nMissileId, int nFlags);   // 0x0000000140467830
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x00000001404586D0
int sub_00000001404586D0(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 1701 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pRecord && pRecord->wSubMissile[0] < 0)
    {
        return 2;
    }

    const int nLevel = sub_00000001403BB470(pMissile);
    int nDivisor = pRecord->nSubMissileFrame[2];
    if (nDivisor < 1)
    {
        nDivisor = 1;
    }

    const int nQuotient = nLevel / nDivisor;
    const int nRange = pRecord->nSubMissileFrame[0] + (nQuotient < 2 ? 2 : nQuotient);
    sub_0000000140467830(pGame, pMissile, nRange, pRecord->nSubMissileFrame[1] - nQuotient < 3 ? 3 : pRecord->nSubMissileFrame[1] - nQuotient, pRecord->wSubMissile[0], 5);
    return sub_0000000140463100(pGame, pMissile);
}
