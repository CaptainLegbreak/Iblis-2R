#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char _unk0x0C[0x158 - 0x0C];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// Its verified body: the link knew which registers it leaves alone.
// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnitList = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (!ppUnitList)
        return nullptr;
    for (D2UnitStrc* pUnit = ppUnitList[0]; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitGUID)
            return pUnit;
    return nullptr;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_1400959F0;
void sub_00000001400959F0(Array_1400959F0* pThis, unsigned long long nRequired);   // 0x00000001400959F0

// An array of units with room for 64 of its own; the capacity's top bit is set while that room is in use.
struct UnitArray_1403650A0
{
    D2UnitStrc** ppUnits;                   // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aOwn[64 * 8];                      // 0x18

    UnitArray_1403650A0() : ppUnits(reinterpret_cast<D2UnitStrc**>(aOwn)), nCount(0), nCapacity(64), bNotOwned(1) {}
    ~UnitArray_1403650A0()
    {
        if (!bNotOwned)
        {
            D2UnitStrc** ppOld = ppUnits;
            sub_0000000140BB4BD0()->Free(ppOld);
        }
    }
    // push_back of a reference that may point into the array itself.
    void PushBack(D2UnitStrc* const& pUnit)
    {
        unsigned long long nIndex = (reinterpret_cast<long long>(&pUnit) - reinterpret_cast<long long>(ppUnits)) >> 3;
        if (nCount == nCapacity)
            sub_00000001400959F0(reinterpret_cast<Array_1400959F0*>(this), nCapacity + 1);
        D2UnitStrc** ppDest = ppUnits + nCount;
        if (nIndex < nCount)
            *ppDest = ppUnits[nIndex];
        else
            *ppDest = pUnit;
        ++nCount;
    }
    D2UnitStrc** begin() { return ppUnits; }
    D2UnitStrc** end() { return ppUnits + nCount; }
};

// A quest's list of players: the player's id and whether the entry is out of use.
struct Entry_1403650A0
{
    unsigned char bGone : 1;                // 0x00
    unsigned int nPlayerId;                 // 0x04
    char unk0x08[0x18 - 0x08];
    Entry_1403650A0* pNext;                 // 0x18
};
struct List_1403650A0
{
    Entry_1403650A0* pFirst;                // 0x00
};
typedef void (*Callback_1403650A0)(D2GameStrc* pGame, void* pQuest, D2UnitStrc* pPlayer, void* pArg);

// Calls a function for every listed player who is still in the game; the players are gathered first, so the callback may change the list.
// 0x00000001403650A0
void sub_00000001403650A0(D2GameStrc* pGame, void* pQuest, Callback_1403650A0 pfnCallback, void* pArg, List_1403650A0* pList)
{
    UnitArray_1403650A0 tPlayers;
    Entry_1403650A0* pNext;
    for (Entry_1403650A0* pEntry = pList->pFirst; pEntry; pEntry = pNext)
    {
        pNext = pEntry->pNext;
        if (pEntry->bGone)
            continue;
        D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pGame, 1, pEntry->nPlayerId);
        if (pPlayer)
            tPlayers.PushBack(pPlayer);
    }
    for (D2UnitStrc* pPlayer : tPlayers)
        pfnCallback(pGame, pQuest, pPlayer, pArg);
}
