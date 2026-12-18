// 0x0000000140455690  Source/D2Game/Missiles/MissMode.cpp
// iblis: std:c++17
// D2R-only server missile do function 41 (missiles.txt pSrvDoFunc), used by miasmaboltcloud, miasmaboltdot and
// miasmachainscloud: a damage pulse, through 0x140466530 when the record's +0x5C is set, else 0x140466EA0 with
// the missile's 0x1403BC370 count (at least 1). The record's +0x15D byte is also at least 1.

struct D2UnitStrc;

// d2match-style context: blz/std max, inlined
template <typename T> __forceinline const T& Max(const T& a, const T& b) { return (a < b) ? b : a; }

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x5C];
    int n5C;                                         // +0x5C
    char _unk0x60[0xFD];
    unsigned char n15D;                              // +0x15D
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int sub_0000000140466530(D2GameStrc* pGame, D2UnitStrc* pMissile, int nCount);   // 0x0000000140466530
int sub_00000001403BC370(D2UnitStrc* pMissile);   // 0x00000001403BC370
int sub_0000000140466EA0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nCount, int nPulses);   // 0x0000000140466EA0

// 0x0000000140455690
int sub_0000000140455690(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 6908 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    const int nCount = Max<unsigned char>(pMissilesTxtRecord->n15D, 1);
    if (pMissilesTxtRecord->n5C > 0)
    {
        return sub_0000000140466530(pGame, pMissile, nCount);
    }

    return sub_0000000140466EA0(pGame, pMissile, nCount, Max(sub_00000001403BC370(pMissile), 1));
}
