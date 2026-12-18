#include "D2Assert.h"
struct D2AiControlStrc { unsigned char pad0000[0x3c]; int nLinkedUnitId; int nLinkedUnitType; };
struct D2MonsterDataStrc { unsigned char pad0000[0x30]; D2AiControlStrc* pUnk30; };
struct D2UnitStrc { unsigned char pad0000[0x10]; D2MonsterDataStrc* pMonsterData; };
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc*, const char*, int); // 0x000000014034A330

inline D2AiControlStrc* CMNACCESS_GetMonsterAiControl(D2UnitStrc* pUnit)
{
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
            return pUnit->pMonsterData->pUnk30;
        }
    }
    return nullptr;
}

// 0x00000001405971B0
void sub_00000001405971B0(D2UnitStrc* pMonster, D2UnitStrc* pLinked)
{
    if (UNITS_GetUnitType(pMonster) != 1)
        return;
    D2AiControlStrc* pAi = CMNACCESS_GetMonsterAiControl(pMonster);
    if (pLinked)
    {
#line 1766 "D2Game\\src\\Ai\\AiUtil.cpp"
        pAi->nLinkedUnitId = UNITS_GetUnitId(pLinked, __FILE__, __LINE__);
        pAi->nLinkedUnitType = UNITS_GetUnitType(pLinked);
    }
    else
    {
        pAi->nLinkedUnitId = -1;
        pAi->nLinkedUnitType = 1;
    }
}
