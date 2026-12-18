#include "D2Assert.h"

struct D2AiControlStrc;
struct D2MonsterDataStrc { unsigned char pad0000[0x30]; D2AiControlStrc* pUnk30; };
struct D2UnitStrc { unsigned char pad0000[0x10]; D2MonsterDataStrc* pMonsterData; };

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit); // 0x00000001402F4190
void sub_00000001405972A0(D2AiControlStrc* pAi, int nFlag, int bSet); // 0x00000001405972A0

// 0x000000014049E090
void MONSTERUNIQUE_SetHostileAiFlag08(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1 || STATLIST_GetUnitAlignment(pUnit) == 2)
        return;

#line 290 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
#line 297 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit->pMonsterData);
        if (pUnit->pMonsterData)
        {
#line 302 "D2Common\\include\\D2Common\\CmnAccess.h"
            D2_ASSERT(pUnit->pMonsterData->pUnk30);
            D2AiControlStrc* pAi = pUnit->pMonsterData->pUnk30;
            if (pAi)
                sub_00000001405972A0(pAi, 8, 1);
        }
    }
}
