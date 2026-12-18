// 0x0000000140449F40  SUNITDMG_GetColdEffect (Iblis-Codex SUnitDmg.cpp): a monster's cold effect for the game's
// difficulty, -50 for everything else. D2R drops the null test and reads the type and class id through accessors.
// mxl2012-d2r: "slow / damage floor: monsters read monstats byte +0x1ba + difficulty, players a fixed -50".
// iblis: std:c++17

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2MonStatsTxt
{
    char _unk0x00[0x1BA];
    char nColdEffect[3];                             // +0x1BA
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0

// 0x0000000140449F40
int SUNITDMG_GetColdEffect(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
    {
        return -50;
    }

    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pUnit, "D2Game\\src\\Unit\\SUnitDmg.cpp", 539));
    if (!pMonStatsTxtRecord)
    {
        return -50;
    }

    return pMonStatsTxtRecord->nColdEffect[pGame->nDifficulty];
}
