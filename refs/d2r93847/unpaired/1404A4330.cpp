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
    D2AiCommandStrc* pFirstCommand;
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
    int nParams[6];
};
struct D2AllocatorStrc;
struct D2AllocatorVTable
{
    void (*pfUnused)();
    void* (*pfAllocate)(D2AllocatorStrc*, unsigned long long, unsigned long long);
};
struct D2AllocatorStrc { const D2AllocatorVTable* pVTable; };
extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_0000000140A20BB0(); // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80(); // 0x0000000140A20C80

// 0x00000001404A4330
D2AiCommandStrc* sub_00000001404A4330(D2GameStrc*, D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAi = CMNACCESS_GetMonsterUnk30(pUnit);
    if (!pAi)
        return nullptr;
    sub_0000000140A20BB0();
    D2AllocatorStrc* pAllocator = sub_0000000140A20C80();
    const auto pfAllocate = pAllocator->pVTable->pfAllocate;
    D2AiCommandStrc* pCmd = static_cast<D2AiCommandStrc*>(pfAllocate(pAllocator, sizeof(D2AiCommandStrc), 0x10));
    memset(pCmd, 0, sizeof(*pCmd));
    if (!pAi->pFirstCommand)
    {
        pAi->pFirstCommand = pCmd;
        pAi->pCurrentCommand = pCmd;
        pCmd->pNext = pCmd;
        pCmd->pPrev = pCmd;
        return pCmd;
    }
    if (pAi->pFirstCommand == pAi->pCurrentCommand)
        pAi->pFirstCommand = pCmd;
    pCmd->pNext = pAi->pCurrentCommand;
    pCmd->pPrev = pAi->pCurrentCommand->pPrev;
    pAi->pCurrentCommand->pPrev = pCmd;
    pCmd->pPrev->pNext = pCmd;
    return pCmd;
}
