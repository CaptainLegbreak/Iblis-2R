// When the check at 0x140294F00 passes for the unit, updates its path (0x14026B2A0) and reports success.
#include "D2Assert.h"

struct Path_140473240;

struct Unit_140473240
{
    int nType;                  // 0x00
    char pad04[0x34];
    Path_140473240* pPath;      // 0x38
};

bool sub_0000000140294F00(Unit_140473240* pUnit, void* pArg);   // 0x0000000140294F00
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014026B2A0(Path_140473240* pPath, Unit_140473240* pUnit, void* pArg3, int nArg4);   // 0x000000014026B2A0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct D2GameStrc;
struct D2SkillStrc;
struct D2UnitStrc;

// 0x0000000140473240
int sub_0000000140473240(D2GameStrc* pGameArg, D2UnitStrc* pUnitArg, D2SkillStrc* pSkill)
{
    void* pGame = (void*)pGameArg;
    Unit_140473240* pUnit = (Unit_140473240*)pUnitArg;
    void* pArg = (void*)pSkill;
    if (sub_0000000140294F00(pUnit, pArg))
    {
        D2_ASSERT(pUnit);
        D2_ASSERT(pUnit->nType != 5);
        sub_000000014026B2A0(pUnit->pPath, pUnit, nullptr, 1);
        return 1;
    }
    return 0;
}
