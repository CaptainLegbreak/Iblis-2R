// 0x0000000140457A10  Source/D2Game/Missiles/MissMode.cpp
// iblis: std:c++17
// D2R-only server missile do function 44 (missiles.txt pSrvDoFunc), used by echoingstrike: every n-th frame
// (n = the record's +0x15D byte, at least 1) a missile with flag 4 re-aims its path at its owner, then it moves
// as 0x140463100 does.

struct D2UnitStrc;
struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x15D];
    unsigned char n15D;                              // +0x15D
};

// d2match: context Max
template <typename T> __forceinline const T& Max(const T& a, const T& b) { return (a < b) ? b : a; }

int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit);   // 0x0000000140342920
void sub_0000000140340E70(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nParam1, int nParam2);   // 0x0000000140340E70
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x0000000140457A10
int sub_0000000140457A10(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    if (pMissile && (sub_00000001403BC0A0(pMissile) & 4))
    {
        D2DynamicPathStrc* pPath = sub_000000014034AE80(pMissile);
        if (pPath)
        {
            D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
            if (pOwner)
            {
#line 7595 "D2Game\\src\\Missiles\\MissMode.cpp"
                const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
                const unsigned int nRate = pMissilesTxtRecord ? pMissilesTxtRecord->n15D : 1;
                if (MISSILE_GetFramesElapsed(pMissile) % static_cast<int>(Max<unsigned int>(nRate, 1)) == 0)
                {
                    PATH_SetTargetUnit(pPath, pOwner);
                    sub_0000000140340E70(pPath, pMissile, 0, 1);
                }
            }
        }
    }

    return sub_0000000140463100(pGame, pMissile);
}
