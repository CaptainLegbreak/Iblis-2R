#include "D2Assert.h"

struct Node_140405D90
{
    char unk0x00[8];
    int nId;                                // 0x08
    char unk0x0C[0x158 - 0xC];
    Node_140405D90* pNext;                  // 0x158
};

struct Owner_140405D90
{
    char unk0x00[8];
    void* pContext;                         // 0x08
};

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

// Finds the node with the given id in the list of kind 3 for the owner's context.
// 0x0000000140405D90
Node_140405D90* sub_0000000140405D90(Owner_140405D90* pThis, int* pId)
{
    int nId = *pId;
    D2_ASSERT(pThis->pContext);
    Node_140405D90** ppHead = reinterpret_cast<Node_140405D90**>(sub_0000000140377260(3, static_cast<D2GameStrc*>(pThis->pContext), nId));
    if (!ppHead)
        return nullptr;
    for (Node_140405D90* pNode = *ppHead; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return pNode;
    }
    return nullptr;
}
