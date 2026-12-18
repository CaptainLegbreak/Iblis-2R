// 0x00000001404A8930  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): the target test 0x1404A6900 passes to its search: a player within 15 of the unit becomes
// the search's target (with its distance) when the unit's MonStats flag (+0x3D, bit 1; CmnAccess.h line 910 assert)
// is clear, or, when set, if 0x1405151E0 accepts the player and it is closer than the target so far.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2MonStatsTxt
{
    unsigned char pad0000[0x3D];
    unsigned char nFlags3D;                            // +0x3D
};

struct AiTacticsTargetSearch
{
    D2UnitStrc* pTarget;                             // +0x00
    char _unk0x08[0x10];
    int nDistance;                                   // +0x18
    char _unk0x1C[0x70 - 0x1C];
};

extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int sub_0000000140596720(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x0000000140596720
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
int sub_00000001405151E0(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pUnit);   // 0x00000001405151E0

inline unsigned int MONSTATS_HasFlag(const D2MonStatsTxt* pMonStatsTxt)
{
#line 910 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pMonStatsTxt);
    if (!pMonStatsTxt)
    {
        return 0;
    }

    return pMonStatsTxt->nFlags3D & gdwBitMasks[1];
}

// 0x00000001404A8930
D2UnitStrc* sub_00000001404A8930(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, AiTacticsTargetSearch* pSearch)
{
    if (UNITS_GetUnitType(pTarget) != 0)
    {
        return nullptr;
    }

    const int nDistance = sub_0000000140596720(pUnit, pTarget);
    if (nDistance > 15)
    {
        return nullptr;
    }

#line 144 "D2Game\\src\\Ai\\AiTactics.cpp"
    if (!MONSTATS_HasFlag(DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__))))
    {
        pSearch->pTarget = pTarget;
        pSearch->nDistance = nDistance;
        return pTarget;
    }

    if (sub_00000001405151E0(pGame, pTarget, pUnit) && nDistance < pSearch->nDistance)
    {
        pSearch->pTarget = pTarget;
        pSearch->nDistance = nDistance;
        return pTarget;
    }

    return nullptr;
}
