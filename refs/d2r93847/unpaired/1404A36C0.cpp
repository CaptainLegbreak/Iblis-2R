#include "D2Assert.h"

struct D2MonStatsTxt
{
    char _unk0x00[0x52];
    short nAi;
};
struct D2MonsterDataStrc
{
    const D2MonStatsTxt* pMonstatsTxt;
};
struct D2UnitStrc
{
    char _unk0x00[0x10];
    D2MonsterDataStrc* pMonsterData;
};
struct D2AiEntryStrc
{
    char _unk0x00[0x20];
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
bool sub_000000014034C730(D2UnitStrc* pUnit, bool bArg1, int nArg2, bool bArg3, bool bArg4); // 0x000000014034C730
// iblis: differs the observed call loads its fourth argument as a byte (mov r9b, 1); the other caller has a zero constant and declares int.
extern D2AiEntryStrc g_0000000142396E90[155]; // 0x0000000142396E90
extern D2AiEntryStrc g_00000001423981F0[]; // 0x00000001423981F0

static __forceinline const D2MonStatsTxt* MONSTER_GetMonStatsTxtFromUnit(D2UnitStrc* pUnit)
{
#line 352 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
#line 359 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit->pMonsterData);
        if (pUnit->pMonsterData)
            return pUnit->pMonsterData->pMonstatsTxt;
    }
    return nullptr;
}

// 0x00000001404A36C0
D2AiEntryStrc* AITHINK_GetAiEntry(D2UnitStrc* pUnit, int nAiMode)
{
    const D2MonStatsTxt* pMonstatsTxt = MONSTER_GetMonStatsTxtFromUnit(pUnit);
    const int bUseMode = static_cast<unsigned>(nAiMode) - 10 > 2 ? 1 : sub_000000014034C730(pUnit, false, 0, true, true);
    const int nMode = bUseMode ? nAiMode : 0;
    if (nMode)
        return &g_00000001423981F0[nMode];

    const short nAi = pMonstatsTxt->nAi;
    if (nAi >= 0 && static_cast<unsigned short>(nAi) < 155)
        return &g_0000000142396E90[nAi];
    return g_0000000142396E90;
}
