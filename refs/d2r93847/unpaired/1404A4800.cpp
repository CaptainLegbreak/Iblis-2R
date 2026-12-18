#include "D2Assert.h"

struct D2GameStrc;
struct D2AiMinionStrc
{
    int nUnitId;
    D2AiMinionStrc* pNext;
};
struct D2AiControlStrc
{
    char _unk0x00[0x50];
    void* pCurrentCommand;
    char _unk0x58[8];
    D2GameStrc* pOwnerGame;
    int nOwnerId;
    int nOwnerType;
    D2AiMinionStrc* pMinionList;
};
struct D2MonsterDataStrc
{
    char _unk0x00[0x30];
    D2AiControlStrc* pUnk30;
};
struct D2UnitStrc
{
    char _unk0x00[0x10];
    D2MonsterDataStrc* pMonsterData;
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

inline D2MonsterDataStrc* CMNACCESS_GetMonsterData(D2UnitStrc* pUnit)
{
#line 290 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
#line 297 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit->pMonsterData);
        return pUnit->pMonsterData;
    }
    return nullptr;
}

inline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(D2UnitStrc* pUnit)
{
    if (!CMNACCESS_GetMonsterData(pUnit))
        return nullptr;

#line 302 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit->pMonsterData->pUnk30);
    return pUnit->pMonsterData->pUnk30;
}

// 0x00000001404A4800
void* AIGENERAL_GetCurrentAiCommand(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = CMNACCESS_GetMonsterUnk30(pUnit);
    if (pAiControl)
        return pAiControl->pCurrentCommand;
    return nullptr;
}
