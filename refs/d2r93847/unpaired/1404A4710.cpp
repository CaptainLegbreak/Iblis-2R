#include "D2Assert.h"

struct D2GameStrc;
struct D2AiCommandStrc;
struct D2AiMinionStrc
{
    int nUnitId;
    D2AiMinionStrc* pNext;
};
struct D2AiControlStrc
{
    char _unk0x00[0x50];
    D2AiCommandStrc* pCurrentCommand;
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


struct D2AiCommandStrc
{
    D2AiCommandStrc* pNext;
    D2AiCommandStrc* pPrev;
    int nCommand;
};
// 0x00000001404A4710
D2AiCommandStrc* AIGENERAL_FindAiCommand(D2UnitStrc* pUnit, int nCommand, int bMakeCurrent)
{
    D2AiControlStrc* pAi = CMNACCESS_GetMonsterUnk30(pUnit);
    if (!pAi || !pAi->pCurrentCommand)
        return nullptr;
    D2AiCommandStrc* pStart = pAi->pCurrentCommand;
    D2AiCommandStrc* pCommand = pStart->pNext;
    while (pCommand->nCommand != nCommand && pCommand != pStart)
        pCommand = pCommand->pNext;
    if (pCommand->nCommand != nCommand)
        return nullptr;
    if (bMakeCurrent)
        pAi->pCurrentCommand = pCommand;
    return pCommand;
}
