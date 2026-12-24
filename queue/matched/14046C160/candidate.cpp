// iblis: std:c++17
// counts one more hit on the unit that this one is after
#include <new>
struct IMemory_14046C160
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_14046C160
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_14046C160* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_14046C160* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_14046C160
{
    struct D2UnitStrc* pUnit;                   // 0x00
    int nHits;                              // 0x08
    __forceinline Item_14046C160() {}
    __forceinline Item_14046C160(const Item_14046C160& t) : pUnit(t.pUnit), nHits(t.nHits) {}
    __forceinline Item_14046C160& operator=(const Item_14046C160& t) { pUnit = t.pUnit; nHits = t.nHits; return *this; }
};

struct Vector_14046C160
{
    Item_14046C160* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_14046C160& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_14046C160* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_14046C160*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_14046C160**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_14046C160* p, Item_14046C160* pEnd, Item_14046C160* pTo)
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
            Item_14046C160* const pNew = static_cast<Item_14046C160*>(Allocate(nNew * sizeof(Item_14046C160), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Item_14046C160* begin() { return pData; }
    __forceinline Item_14046C160* end() { return pData + nSize; }
    __forceinline void PushBack(const Item_14046C160& tValue);
};

__forceinline void Vector_14046C160::PushBack(const Item_14046C160& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_14046C160* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

#include "D2Assert.h"
struct D2UnitStrc;
static __forceinline Item_14046C160* Find(Item_14046C160* p, Item_14046C160* pEnd, D2UnitStrc* pUnit)
{
    for (; p != pEnd; ++p)
        if (p->pUnit == pUnit)
            break;
    return p;
}
struct Mind_14046C160
{
    void* p00;                              // 0x00
    void (*pThink)();                       // 0x08
};
struct UnitData_14046C160
{
    char a00[0x30];                         // 0x00
    Mind_14046C160* pMind;                          // 0x38
};
struct Path_14046C160
{
    char a00[0x70];                         // 0x00
    D2UnitStrc* pTarget;                        // 0x70
};
struct D2UnitStrc
{
    int nType;                              // 0x00
    int n04;                                // 0x04
    int nClass;                             // 0x08
    int n0C;                                // 0x0C
    UnitData_14046C160* pData;                      // 0x10
    char a18[0x20];                         // 0x18
    Path_14046C160* pPath;                          // 0x38
};
struct D2GameStrc
{
    char a00[0x106];                        // 0x000
    unsigned char nVersion;                 // 0x106
};
struct State_14046C160
{
    char a00[0x10];                         // 0x00
    int n10;                                // 0x10
    char a14[0x5C];                         // 0x14
    int n70;                                // 0x70
    Vector_14046C160 tHits;                               // 0x78
};
struct Context_14046C160
{
    D2UnitStrc* pUnit;                          // 0x00
    State_14046C160* pState;                        // 0x08
};
void sub_0000000140471810();   // 0x0000000140471810
void* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
// iblis: differs the same function, seen through the types this unit names
D2UnitStrc* sub_000000014046BF50(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014046BF50
int sub_000000014032E420(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool b);   // 0x000000014032E420
// iblis: differs the same function, seen through the types this unit names
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
// iblis: differs the same function, seen through the types this unit names
static __forceinline D2UnitStrc* GetTarget(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->nType != 5);
    if (!pUnit->pPath)
        return nullptr;
    D2UnitStrc* const p = pUnit->pPath->pTarget;
    return p != pUnit ? p : nullptr;
}

// 0x000000014046C160
void sub_14046C160(D2GameStrc* pGame, void* pUnused, D2UnitStrc* pUnit, Context_14046C160* pContext)
{
    State_14046C160* const pState = pContext->pState;
    ++pState->n70;
    if (pContext->pUnit == pUnit || pState->n10 <= 0)
        return;
    if (!pUnit || pUnit->nType != 1 || !pUnit->pData || !pUnit->pData->pMind || pUnit->pData->pMind->pThink != sub_0000000140471810)
        return;
    if (!sub_00000001400670E0(pGame->nVersion, pUnit->nClass))
        return;
    D2UnitStrc* pTarget = sub_000000014046BF50(pGame, pUnit);
    if (!pTarget || !sub_000000014032E420(pGame, pUnit, pTarget, true))
    {
        sub_000000014032D070(pGame, pUnit);
        pTarget = GetTarget(pUnit);
        if (!pTarget || !sub_000000014032E420(pGame, pUnit, pTarget, true))
            return;
    }
    Item_14046C160* const p = Find(pState->tHits.begin(), pState->tHits.end(), pTarget);
    if (p != pState->tHits.end())
    {
        ++p->nHits;
        return;
    }
    Item_14046C160 tNew;
    tNew.pUnit = pTarget;
    tNew.nHits = 1;
    pState->tHits.PushBack(tNew);
}
