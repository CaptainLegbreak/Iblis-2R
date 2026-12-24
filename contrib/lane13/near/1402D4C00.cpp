#include "D2Assert.h"

struct Data_1402D4C00
{
    char unk0x00[0x14];
    unsigned int nFlags14;                  // 0x14
    unsigned int nFlags18;                  // 0x18
};
struct Node_1402D4C00
{
    int nType;                              // 0x00
    int n04;                                // 0x04
    int nId;                                // 0x08
    int n0C;                                // 0x0C
    Data_1402D4C00* pData;                  // 0x10
    char unk0x18[0x158 - 0x18];
    Node_1402D4C00* pNext;                  // 0x158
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

inline unsigned int Flag14_1402D4C00(const Node_1402D4C00* pNode)
{
    if (!pNode->pData)
        return 0;
    return pNode->pData->nFlags14 & 1;
}
inline unsigned int Flag18_1402D4C00(const Node_1402D4C00* pNode)
{
    if (!pNode->pData)
        return 0;
    return pNode->pData->nFlags18 & 0x20;
}
// Whether the item with the given id is gone or carries one of two flags (bit 0 of the first flags, bit 5 of the second).
// 0x00000001402D4C00
int sub_00000001402D4C00(D2GameStrc* pGame, int nId)
{
    D2_ASSERT(pGame);
    Node_1402D4C00** ppHead = reinterpret_cast<Node_1402D4C00**>(sub_000000014032BC10(4, pGame, nId));
    Node_1402D4C00* pNode = ppHead ? *ppHead : nullptr;
    for (; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            break;
    }
    if (!pNode || pNode->nType != 4)
        return 1;
    if (Flag14_1402D4C00(pNode) || Flag18_1402D4C00(pNode))
        return 1;
    return 0;
}
