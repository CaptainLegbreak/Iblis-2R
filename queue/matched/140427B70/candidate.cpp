// When the check at 0x14024DF40 passes for the unit, updates its path (0x140224420) and reports success.
#include "D2Assert.h"

struct Path_140427B70;

struct Unit_140427B70
{
    int nType;                  // 0x00
    char pad04[0x34];
    Path_140427B70* pPath;      // 0x38
};

bool sub_000000014024DF40(Unit_140427B70* pUnit, void* pArg);   // 0x000000014024DF40
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140224420(Path_140427B70* pPath, Unit_140427B70* pUnit, void* pArg3, int nArg4);   // 0x0000000140224420
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct D2GameStrc;
struct D2SkillStrc;
struct D2UnitStrc;

// 0x0000000140427B70
int sub_0000000140427B70(D2GameStrc* pGameArg, D2UnitStrc* pUnitArg, D2SkillStrc* pSkill)
{
    void* pGame = (void*)pGameArg;
    Unit_140427B70* pUnit = (Unit_140427B70*)pUnitArg;
    void* pArg = (void*)pSkill;
    if (sub_000000014024DF40(pUnit, pArg))
    {
        D2_ASSERT(pUnit);
        D2_ASSERT(pUnit->nType != 5);
        sub_0000000140224420(pUnit->pPath, pUnit, nullptr, 1);
        return 1;
    }
    return 0;
}
