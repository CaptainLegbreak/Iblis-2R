#include "D2Assert.h"
struct D2UnitStrc;
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

struct D2UnitStrc { char unknown[8]; unsigned int id; char gap[0x158-0xC]; D2UnitStrc* pListNext; };
struct Action_140359300 { char unknown[8]; unsigned int nId; char gap[0x20-0xC]; D2GameStrc* pGame; char aData[0x18]; char aData2[0x10]; };
namespace
{
// The verified unit-list lookup, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did.
// 0x0000000140377260
__declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}
}
void sub_000000014034CB80(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData, bool bSet, void* pData2, void* pArg); // 0x000000014034CB80
// Finds the action's player by id and, when *pEnabled is set, hands it the action's data.
// 0x0000000140359300
void sub_0000000140359300(Action_140359300* pAction, unsigned char* pEnabled)
{
    D2GameStrc* pGame = pAction->pGame;
    unsigned char bEnabled = *pEnabled;
    unsigned int nId = pAction->nId;
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_0000000140377260(0, pGame, nId);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nId)
            {
                if (bEnabled)
                    sub_000000014034CB80(pAction->pGame, pUnit, pAction->aData, true, pAction->aData2, *reinterpret_cast<void**>(reinterpret_cast<char*>(pAction)+0x10));
                return;
            }
        }
    }
}
