#include "D2Assert.h"

struct D2GameStrc;
struct D2AiMinionStrc { int nUnitId; D2AiMinionStrc* pNext; };
struct D2AiControlStrc { char pad0[0x70]; D2AiMinionStrc* pMinionList; };
struct D2MonsterDataStrc { char pad0[0x30]; D2AiControlStrc* pUnk30; };
struct D2UnitStrc { char pad0[0x10]; D2MonsterDataStrc* pMonsterData; };
struct D2AllocatorStrc;
struct D2AllocatorVTableStrc
{
    void (*pfReserved0)();
    void* (*pfAlloc)(D2AllocatorStrc*, unsigned long long, unsigned long long);
};
struct D2AllocatorStrc { const D2AllocatorVTableStrc* pVTable; };
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc*, const char*, int); // 0x000000014034A330
void sub_0000000140A20BB0(); // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80(); // 0x0000000140A20C80

__forceinline D2AiControlStrc* GetAi(D2UnitStrc* pUnit)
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

// 0x00000001404A4FC0
void sub_00000001404A4FC0(D2GameStrc*, D2UnitStrc* pLeader, D2UnitStrc* pMinion)
{
    if (UNITS_GetUnitType(pLeader) != 1)
        return;

    D2AiControlStrc* pAi = GetAi(pLeader);
    sub_0000000140A20BB0();
    D2AllocatorStrc* pAlloc = sub_0000000140A20C80();
    const auto pfAlloc = pAlloc->pVTable->pfAlloc;
    D2AiMinionStrc* pNode = static_cast<D2AiMinionStrc*>(pfAlloc(pAlloc, sizeof(D2AiMinionStrc), 16));
    *pNode = {};
#line 520 "D2Game\\src\\Ai\\AiGeneral.cpp"
    pNode->nUnitId = UNITS_GetUnitId(pMinion, __FILE__, __LINE__);
    if (pAi->pMinionList)
        pNode->pNext = pAi->pMinionList;
    pAi->pMinionList = pNode;
}
