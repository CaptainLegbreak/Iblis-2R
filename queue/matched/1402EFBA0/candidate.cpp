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

// non-original: the verified 0x14032BC10 kept in this unit (internal linkage, noinline) so the compiler knows it leaves r8 alone, as LTCG did.
namespace Known_14032BC10
{
__declspec(noinline)
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

struct MinionList_1402EFBA0
{
    char unk0x00[0x88];
    int* pGUIDs;                            // 0x88
    unsigned long long nGUIDs;              // 0x90

    __forceinline int* begin() { return pGUIDs; }
    __forceinline int* end() { return pGUIDs + nGUIDs; }
};
struct D2MonsterData_1402EFBA0
{
    char unk0x00[0x30];
    MinionList_1402EFBA0* pMinions;         // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    int id;                           // 0x08
    int mode;                               // 0x0C
    D2MonsterData_1402EFBA0* pMonsterData;  // 0x10
    char pad18[0x140];
    D2UnitStrc* pListNext;                 // 0x158
};

bool sub_00000001402EF8F0(D2UnitStrc* pUnit, D2UnitStrc* pMinion);   // 0x00000001402EF8F0

struct Held_14005FCE0
{
    virtual void Destroy(int nFlags);
    virtual void Call(D2UnitStrc** ppUnit);
};
struct Tagged14005F1C0
{
    union
    {
        unsigned long long nValue;          // the held object's address, bit 0 set when it is on the heap
        unsigned char bHeap : 1;
    };
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_1402EFBA0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline Held_14005FCE0* Get() { return tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged; }
    __forceinline void operator()(D2UnitStrc* pUnit) { Get()->Call(&pUnit); }
    __forceinline ~Function_1402EFBA0()
    {
        Held_14005FCE0* pHeld = Get();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

static __forceinline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nType, int nGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = Known_14032BC10::sub_000000014032BC10(nType, pGame, (unsigned int)nGUID);
    if (ppList)
    {
        for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nGUID)
                return pUnit;
        }
    }
    return nullptr;
}

// Calls the function for each of the monster's minions that passes 0x1402EF8F0.
// 0x00000001402EFBA0
void sub_00000001402EFBA0(D2GameStrc* pGame, D2UnitStrc* pUnit, Function_1402EFBA0 fnEach)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData || !pUnit->pMonsterData->pMinions)
        return;
    MinionList_1402EFBA0* pMinions = pUnit->pMonsterData->pMinions;
    for (int* pGUID = pMinions->begin(), *pEnd = pMinions->end(); pGUID != pEnd; ++pGUID)
    {
        D2UnitStrc* pMinion = FindUnit(pGame, 1, *pGUID);
        if (sub_00000001402EF8F0(pUnit, pMinion))
            fnEach(pMinion);
    }
}
