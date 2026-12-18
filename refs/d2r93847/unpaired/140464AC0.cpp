// 0x0000000140464AC0  Source/D2Game/Missiles/MissMode.cpp
// iblis: std:c++17
// Runs the missile's missiles.txt function at +0x2E from the D2R function table, when it has a valid one.
struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2UnitStrc;

struct D2MissilesTxt
{
    char _unk0x00[0x2E];
    short wSrvHitFunc;                               // +0x2E
};

typedef void(__fastcall* MissileSrvHitFunc)(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit);

extern MissileSrvHitFunc gpMissileSrvHitFunctions[];   // 0x0000000142391030
extern int gnMissileSrvHitFunctions;   // 0x0000000142391404

int MISSILE_GetClassId(D2UnitStrc* pMissile);   // 0x00000001403BAEF0
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040

// 0x0000000140464AC0
void sub_0000000140464AC0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, MISSILE_GetClassId(pMissile));
    if (pMissilesTxtRecord && pMissilesTxtRecord->wSrvHitFunc > 0 && pMissilesTxtRecord->wSrvHitFunc < gnMissileSrvHitFunctions)
    {
        gpMissileSrvHitFunctions[pMissilesTxtRecord->wSrvHitFunc](pGame, pMissile, pUnit);
    }
}
