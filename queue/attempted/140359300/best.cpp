#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc { char unknown[8]; unsigned int dwUnitId; char gap[0x158-0xC]; D2UnitStrc* pListNext; };
struct Action_140359300 { char unknown[8]; unsigned int nId; char gap[0x20-0xC]; D2GameStrc* pGame; char aData[0x18]; char aData2[0x10]; };
D2UnitStrc** sub_0000000140377260(int nType, D2GameStrc* pGame, unsigned int nId); // 0x0000000140377260
void sub_000000014034CB80(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData, bool bSet, void* pData2, void* pArg); // 0x000000014034CB80
// 0x0000000140359300
void sub_0000000140359300(Action_140359300* pAction, unsigned char* pEnabled)
{
    D2GameStrc* pGame = pAction->pGame;
    unsigned char bEnabled = *pEnabled;
    unsigned int nId = pAction->nId;
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_0000000140377260(0, pGame, nId);
    D2UnitStrc* pUnit = ppUnit ? *ppUnit : nullptr;
    while (pUnit && pUnit->dwUnitId != nId) pUnit = pUnit->pListNext;
    if (pUnit && bEnabled)
        sub_000000014034CB80(pGame, pUnit, pAction->aData, true, pAction->aData2, *reinterpret_cast<void**>(reinterpret_cast<char*>(pAction)+0x10));
}
