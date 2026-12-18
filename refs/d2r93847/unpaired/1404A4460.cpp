#include "D2Assert.h"

struct D2GameStrc;

struct D2AiCmdStrc
{
    D2AiCmdStrc* pNext;
    D2AiCmdStrc* pPrev;
};
struct D2AiControlStrc
{
    unsigned char padding[0x50];
    D2AiCmdStrc* pCurrentCmd;
    D2AiCmdStrc* pLastCmd;
};
struct D2MonsterDataStrc
{
    unsigned char padding[0x30];
    D2AiControlStrc* pUnk30;
};
struct D2UnitStrc
{
    unsigned char padding[0x10];
    D2MonsterDataStrc* pMonsterData;
};
struct D2AllocatorStrc
{
    virtual void Fn00();
    virtual void Fn08();
    virtual void Fn10();
    virtual void Fn18();
    virtual void Free(void* pMemory);
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
void sub_0000000140A20BB0(); // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80(); // 0x0000000140A20C80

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

// 0x00000001404A4460
void AIGENERAL_FreeCurrentAiCommand(D2GameStrc*, D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = CMNACCESS_GetMonsterUnk30(pUnit);
    if (!pAiControl)
        return;

    D2AiCmdStrc* pCommand = pAiControl->pCurrentCmd;
    if (!pCommand)
        return;

    if (pCommand != pCommand->pNext)
    {
        if (pAiControl->pLastCmd == pCommand)
            pAiControl->pLastCmd = pCommand->pNext;
        pAiControl->pCurrentCmd = pCommand->pNext;
        pCommand->pPrev->pNext = pCommand->pNext;
        pCommand->pNext->pPrev = pCommand->pPrev;
    }
    else
    {
        pAiControl->pLastCmd = nullptr;
        pAiControl->pCurrentCmd = nullptr;
    }
    sub_0000000140A20BB0();
    sub_0000000140A20C80()->Free(pCommand);
}
