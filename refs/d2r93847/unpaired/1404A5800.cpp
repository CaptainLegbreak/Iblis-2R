#include "D2Assert.h"

struct D2GameStrc;
struct D2AiMinionStrc
{
    int nUnitId;
    D2AiMinionStrc* pNext;
};
struct D2AiControlStrc
{
    char _unk0x00[0x60];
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
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
D2UnitStrc* sub_00000001404A53C0(D2UnitStrc* pMonster); // 0x00000001404A53C0
void* sub_0000000140417910(D2UnitStrc* pUnit); // 0x0000000140417910
void sub_00000001405972A0(D2AiControlStrc* pAiControl, int nMask, int bSet); // 0x00000001405972A0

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

// 0x00000001404A5800
void sub_00000001404A5800(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerId, int nOwnerType, int bFlag1, int bFlag2)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return;

    D2AiControlStrc* pAiControl = CMNACCESS_GetMonsterUnk30(pUnit);
    D2UnitStrc* pOldOwner = sub_00000001404A53C0(pUnit);
#line 447 "D2Game\\src\\Ai\\AiGeneral.cpp"
    if (pOldOwner && UNITS_GetUnitId(pOldOwner, __FILE__, __LINE__) != nOwnerId && UNITS_GetUnitType(pOldOwner) == 1)
    {
        if (pOldOwner == pUnit)
        {
#line 452 "D2Game\\src\\Ai\\AiGeneral.cpp"
            D2_ASSERT(!pAiControl->pMinionList);
        }
        else if (D2AiControlStrc* pOldAiControl = static_cast<D2AiControlStrc*>(sub_0000000140417910(pOldOwner)))
        {
            for (D2AiMinionStrc* pMinion = pOldAiControl->pMinionList; pMinion; pMinion = pMinion->pNext)
            {
#line 459 "D2Game\\src\\Ai\\AiGeneral.cpp"
                D2_ASSERT(pMinion->nUnitId != UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
            }
        }
    }

    sub_00000001405972A0(pAiControl, 2, bFlag2);
    sub_00000001405972A0(pAiControl, 1, bFlag1);
    pAiControl->nOwnerId = nOwnerId;
    pAiControl->nOwnerType = nOwnerType;
    pAiControl->pOwnerGame = pGame;
}
