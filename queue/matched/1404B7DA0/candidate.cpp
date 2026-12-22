// iblis: std:c++17
// counts one more hit on the unit that this one is after
#include <new>
struct IMemory_1404B7DA0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1404B7DA0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1404B7DA0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1404B7DA0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_1404B7DA0
{
    struct Unit_1404B7DA0* pUnit;                   // 0x00
    int nHits;                              // 0x08
    __forceinline Item_1404B7DA0() {}
    __forceinline Item_1404B7DA0(const Item_1404B7DA0& t) : pUnit(t.pUnit), nHits(t.nHits) {}
    __forceinline Item_1404B7DA0& operator=(const Item_1404B7DA0& t) { pUnit = t.pUnit; nHits = t.nHits; return *this; }
};

struct Vector_1404B7DA0
{
    Item_1404B7DA0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1404B7DA0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1404B7DA0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1404B7DA0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1404B7DA0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1404B7DA0* p, Item_1404B7DA0* pEnd, Item_1404B7DA0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            const unsigned long long nNew = nCapacity + (nCapacity + nCapacity / 2 >= nWanted ? nCapacity / 2 : nWanted - nCapacity);
            nCapacity = nNew;
            Item_1404B7DA0* const pNew = static_cast<Item_1404B7DA0*>(Allocate(nNew * sizeof(Item_1404B7DA0), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Item_1404B7DA0* begin() { return pData; }
    __forceinline Item_1404B7DA0* end() { return pData + nSize; }
    __forceinline void PushBack(const Item_1404B7DA0& tValue);
};

__forceinline void Vector_1404B7DA0::PushBack(const Item_1404B7DA0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1404B7DA0* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

#include "D2Assert.h"
struct Unit_1404B7DA0;
static __forceinline Item_1404B7DA0* Find(Item_1404B7DA0* p, Item_1404B7DA0* pEnd, Unit_1404B7DA0* pUnit)
{
    for (; p != pEnd; ++p)
        if (p->pUnit == pUnit)
            break;
    return p;
}
struct Mind_1404B7DA0
{
    void* p00;                              // 0x00
    void (*pThink)();                       // 0x08
};
struct UnitData_1404B7DA0
{
    char a00[0x38];                         // 0x00
    Mind_1404B7DA0* pMind;                          // 0x38
};
struct Path_1404B7DA0
{
    char a00[0x70];                         // 0x00
    Unit_1404B7DA0* pTarget;                        // 0x70
};
struct Unit_1404B7DA0
{
    int nType;                              // 0x00
    int n04;                                // 0x04
    int nClass;                             // 0x08
    int n0C;                                // 0x0C
    UnitData_1404B7DA0* pData;                      // 0x10
    char a18[0x20];                         // 0x18
    Path_1404B7DA0* pPath;                          // 0x38
};
struct Game_1404B7DA0
{
    char a00[0x106];                        // 0x000
    unsigned char nVersion;                 // 0x106
};
struct State_1404B7DA0
{
    char a00[0x10];                         // 0x00
    int n10;                                // 0x10
    char a14[0x5C];                         // 0x14
    int n70;                                // 0x70
    Vector_1404B7DA0 tHits;                               // 0x78
};
struct Context_1404B7DA0
{
    Unit_1404B7DA0* pUnit;                          // 0x00
    State_1404B7DA0* pState;                        // 0x08
};
void sub_00000001404BD5B0();   // 0x00000001404BD5B0
void* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
// iblis: differs the same function, seen through the types this unit names
Unit_1404B7DA0* sub_00000001404B7B90(Game_1404B7DA0* pGame, Unit_1404B7DA0* pUnit);   // 0x00000001404B7B90
int sub_0000000140379B10(Game_1404B7DA0* pGame, Unit_1404B7DA0* pUnit, Unit_1404B7DA0* pTarget, bool b);   // 0x0000000140379B10
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140378760(Game_1404B7DA0* pGame, Unit_1404B7DA0* pUnit);   // 0x0000000140378760
// iblis: differs the same function, seen through the types this unit names
static __forceinline Unit_1404B7DA0* GetTarget(Unit_1404B7DA0* pUnit)
{
    D2_ASSERT(pUnit->nType != 5);
    if (!pUnit->pPath)
        return nullptr;
    Unit_1404B7DA0* const p = pUnit->pPath->pTarget;
    return p != pUnit ? p : nullptr;
}

// 0x00000001404B7DA0
void sub_1404B7DA0(Game_1404B7DA0* pGame, void* pUnused, Unit_1404B7DA0* pUnit, Context_1404B7DA0* pContext)
{
    State_1404B7DA0* const pState = pContext->pState;
    ++pState->n70;
    if (pContext->pUnit == pUnit || pState->n10 <= 0)
        return;
    if (!pUnit || pUnit->nType != 1 || !pUnit->pData || !pUnit->pData->pMind || pUnit->pData->pMind->pThink != sub_00000001404BD5B0)
        return;
    if (!sub_000000014006CAE0(pGame->nVersion, pUnit->nClass))
        return;
    Unit_1404B7DA0* pTarget = sub_00000001404B7B90(pGame, pUnit);
    if (!pTarget || !sub_0000000140379B10(pGame, pUnit, pTarget, true))
    {
        sub_0000000140378760(pGame, pUnit);
        pTarget = GetTarget(pUnit);
        if (!pTarget || !sub_0000000140379B10(pGame, pUnit, pTarget, true))
            return;
    }
    Item_1404B7DA0* const p = Find(pState->tHits.begin(), pState->tHits.end(), pTarget);
    if (p != pState->tHits.end())
    {
        ++p->nHits;
        return;
    }
    Item_1404B7DA0 tNew;
    tNew.pUnit = pTarget;
    tNew.nHits = 1;
    pState->tHits.PushBack(tNew);
}
