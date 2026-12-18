// 0x00000001404600D0  D2Game\src\Missiles\MissMode.cpp  (D2R)
// Adapted from Iblis-Codex MISSMODE_SrvHit32_CairnStones (1.14d): the Cairn Stones missile opens the portal (param at
// +0x68 of its missiles.txt record) when it ends without a target.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x68];
    int dwParam3;                                    // +0x68
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
unsigned char sub_00000001403BC110(D2UnitStrc* pMissile);   // 0x00000001403BC110
void sub_00000001404648D0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nLevelId);   // 0x00000001404648D0

// 0x00000001404600D0
int sub_00000001404600D0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 5082 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (pMissilesTxtRecord && !pUnit && !sub_00000001403BC110(pMissile))
    {
        sub_00000001404648D0(pGame, pMissile, pMissilesTxtRecord->dwParam3);
    }

    return 0;
}
