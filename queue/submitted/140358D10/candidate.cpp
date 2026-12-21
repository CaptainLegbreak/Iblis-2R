#include "D2Assert.h"
struct D2UnitStrc
{
    char _unk0x00[0x08];
    unsigned int id;              // 0x08
    char _unk0x0C[0x14C];
    D2UnitStrc* pListNext;              // 0x158
};
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};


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

struct Context_140358D10
{
    char _unk0x00[0x08];
    unsigned int nPlayerGUID;           // 0x08
    D2GameStrc* pGame;                  // 0x10
    char aData[0x10];                   // 0x18
};

void NPC_HandleDialogMessage(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData, bool bFlag);   // 0x000000014034FE60

// Finds the context's player by GUID and, when *pbEnabled is set, hands it the context's data.
// 0x0000000140358D10
void sub_0000000140358D10(Context_140358D10* pContext, const bool* pbEnabled)
{
    D2GameStrc* pGame = pContext->pGame;
    bool bEnabled = *pbEnabled;
    unsigned int nGUID = pContext->nPlayerGUID;
    D2_ASSERT(pGame);

    D2UnitStrc** ppBucket = sub_0000000140377260(0, pGame, nGUID);
    if (!ppBucket)
        return;

    for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == nGUID)
        {
            if (bEnabled)
                NPC_HandleDialogMessage(pGame, pUnit, pContext->aData, true);
            return;
        }
    }
}
