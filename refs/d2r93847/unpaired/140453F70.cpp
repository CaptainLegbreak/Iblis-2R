// 0x0000000140453F70  Source/D2Game/Missiles/MissMode.cpp
// A missile server damage function D2R added: puts the missile's progressive overlay on the hit unit.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2DamageStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x58];
    short wProgOverlay;                              // +0x58
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer);   // 0x0000000140349020

// 0x0000000140453F70
void sub_0000000140453F70(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
#line 6210 "D2Game\\src\\Missiles\\MissMode.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == 3);
#line 6211 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (pMissilesTxtRecord && pUnit && pMissilesTxtRecord->wProgOverlay > 0)
    {
        UNITS_SetOverlay(pUnit, pMissilesTxtRecord->wProgOverlay, 0);
    }
}
