#include "D2Assert.h"

struct Data_14031E6F0
{
    char unk0x00[0x14];
    unsigned int nFlags14;                  // 0x14
    unsigned int nFlags18;                  // 0x18
};
struct Node_14031E6F0
{
    int nType;                              // 0x00
    int n04;                                // 0x04
    int nId;                                // 0x08
    int n0C;                                // 0x0C
    Data_14031E6F0* pData;                  // 0x10
    char unk0x18[0x158 - 0x18];
    Node_14031E6F0* pNext;                  // 0x158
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

inline unsigned int Flag14_14031E6F0(const Node_14031E6F0* pNode)
{
    if (!pNode->pData)
        return 0;
    return pNode->pData->nFlags14 & 1;
}
inline unsigned int Flag18_14031E6F0(const Node_14031E6F0* pNode)
{
    if (!pNode->pData)
        return 0;
    return pNode->pData->nFlags18 & 0x20;
}
// Whether the item with the given id is gone or carries one of two flags (bit 0 of the first flags, bit 5 of the second).
// 0x000000014031E6F0
int sub_000000014031E6F0(D2GameStrc* pGame, int nId)
{
    D2_ASSERT(pGame);
    Node_14031E6F0** ppHead = reinterpret_cast<Node_14031E6F0**>(sub_0000000140377260(4, pGame, nId));
    Node_14031E6F0* pNode = ppHead ? *ppHead : nullptr;
    for (; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            break;
    }
    if (!pNode || pNode->nType != 4)
        return 1;
    if (Flag14_14031E6F0(pNode) || Flag18_14031E6F0(pNode))
        return 1;
    return 0;
}
