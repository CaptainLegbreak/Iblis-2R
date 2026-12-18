#include "D2Assert.h"
struct D2GameStrc;
struct D2AiControlStrc
{
    unsigned char pad0[0x14];
    int nModeType;
    unsigned char pad18[0x20];
    unsigned short nFlags;
    unsigned char pad3A[0xA];
    int dwAiParam[3];
    unsigned char pad50[0x10];
    D2GameStrc* pOwnerGame;
    int nOwnerId;
    int nOwnerType;
};
struct D2MonsterDataStrc { unsigned char pad0[0x30]; D2AiControlStrc* pUnk30; };
struct D2UnitStrc { unsigned char pad0[0x10]; D2MonsterDataStrc* pMonsterData; };
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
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
// 0x00000001404A5B90
void AIGENERAL_SetAiParameter(D2UnitStrc* pUnit, int nIndex, int nValue)
{
    if (D2AiControlStrc* pAi = GetAi(pUnit))
    {
        switch (nIndex)
        {
        case 1: pAi->dwAiParam[0] = nValue; break;
        case 2: pAi->dwAiParam[1] = nValue; break;
        case 3: pAi->dwAiParam[2] = nValue; break;
        }
    }
}
