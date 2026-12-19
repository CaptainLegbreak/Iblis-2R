#include "D2Assert.h"
// Actual complete generic game-unit hash helper private noinline, independentlycompared112B; typedgame/item view of originalvoidowner.
// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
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

__declspec(noinline)
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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


struct D2UnitStrc
{
    char aUnk000[0x08];
    int id;                                    // 0x08
    char aUnk00C[0x158 - 0x0C];
    D2UnitStrc* pListNext;                      // 0x158
};

struct Key_14041ED50
{
    int nId;                                    // 0x00
    char aUnk04[0x10 - 0x04];
};


// Returns true when some key in [pFirst, pLast) has no node with its id in the kind-4 list that 0x140377260 finds
// for it (or no list at all).
// 0x000000014041ED50
bool sub_000000014041ED50(Key_14041ED50* pFirst, Key_14041ED50* pLast, D2GameStrc** ppOwner)
{
    for (; pFirst != pLast; ++pFirst)
    {
        D2_ASSERT(*ppOwner);
        int nId = pFirst->nId;
        auto pList = sub_0000000140377260(4, *ppOwner, nId);
        if (!pList)
            return true;
        D2UnitStrc* pNode = *pList;
        for (; pNode; pNode = pNode->pListNext)
        {
            if (pNode->id == nId)
                break;
        }
        if (!pNode)
            return true;
    }
    return false;
}
