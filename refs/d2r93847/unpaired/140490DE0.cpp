// 0x0000000140490DE0  D2Game\src\Unit\SUnit.cpp
// From D2MOO's SUNIT_IterateUnitsOfType (D2Game/src/UNIT/SUnit.cpp). The brief's Codex pairing
// (SUNIT_UpdateUnitPath) is another function. D2R also walks missiles, skips units in state 7 or 186,
// reads the next unit before the callback, and returns the unit the callback stopped on.
#include "D2Assert.h"

struct D2UnitStrc
{
    unsigned char unk0x00[0x158];
    D2UnitStrc* pListNext;
};
struct D2GameStrc
{
    unsigned char unk0x00[0x2230];
    D2UnitStrc* pUnitList[6][128];
};

typedef int(*SUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0

// 0x0000000140490DE0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate)
{
#line 1839 "D2Game\\src\\Unit\\SUnit.cpp"
    D2_ASSERT(pGame);
#line 1840 "D2Game\\src\\Unit\\SUnit.cpp"
    D2_ASSERT(pfIterate);

    D2UnitStrc** ppUnitList = nullptr;
    if (nType == 0)
    {
        ppUnitList = pGame->pUnitList[0];
    }
    else if (nType == 1)
    {
        ppUnitList = pGame->pUnitList[1];
    }
    else if (nType == 3)
    {
        ppUnitList = pGame->pUnitList[4];
    }
    else
    {
        return nullptr;
    }

    for (int i = 0; i < 128; ++ppUnitList, ++i)
    {
        D2UnitStrc* pUnit = *ppUnitList;
        while (pUnit)
        {
            D2UnitStrc* pNext = pUnit->pListNext;
            if (!STATES_CheckState(pUnit, 7) && !STATES_CheckState(pUnit, 186) && pfIterate(pGame, pUnit, pArg) == 1)
            {
                return pUnit;
            }
            pUnit = pNext;
        }
    }

    return nullptr;
}
