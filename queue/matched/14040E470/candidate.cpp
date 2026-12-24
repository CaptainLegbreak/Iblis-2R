#include "D2Assert.h"

struct Node_14040E470
{
    char unk0x00[8];
    int nId;                                // 0x08
    char unk0x0C[0x158 - 0xC];
    Node_14040E470* pNext;                  // 0x158
};

struct Holder_14040E470
{
    void* pContext;                         // 0x00
};

struct Owner_14040E470
{
    char unk0x00[8];
    Holder_14040E470* pHolder;              // 0x08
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
// 0x000000014032BC10
__declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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
// 0x000000014040E470
Node_14040E470* sub_000000014040E470(Owner_14040E470* pThis, int* pId)
{
    Holder_14040E470* pHolder = pThis->pHolder;
    int nId = *pId;
    D2_ASSERT(pHolder->pContext);
    Node_14040E470** ppHead = reinterpret_cast<Node_14040E470**>(sub_000000014032BC10(3, static_cast<D2GameStrc*>(pHolder->pContext), nId));
    if (!ppHead)
        return nullptr;
    for (Node_14040E470* pNode = *ppHead; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return pNode;
    }
    return nullptr;
}
