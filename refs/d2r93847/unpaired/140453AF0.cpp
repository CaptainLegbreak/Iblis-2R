// 0x0000000140453AF0  Source/D2Game/Missiles/MissMode.cpp
// A missile server damage function D2R added: the freeze length of the hit takes the cold length.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt;

struct D2DamageStrc
{
    char _unk0x000[0x118];
    int dwColdLen;                                   // +0x118
    int dwFrzLen;                                    // +0x11C
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040

// 0x0000000140453AF0
void sub_0000000140453AF0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
#line 6103 "D2Game\\src\\Missiles\\MissMode.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == 3);
#line 6104 "D2Game\\src\\Missiles\\MissMode.cpp"
    if (DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__)))
    {
        pDamage->dwFrzLen = pDamage->dwColdLen;
    }
}
