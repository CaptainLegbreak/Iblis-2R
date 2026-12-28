// iblis: std:c++17
#include <new>
#include <string.h>

struct D2UnitStrc;
struct IAllocator_415AEB00
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2PropertyStrc
{
    int nPropertyCode;                      // 0x00
    int nLayer;                             // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};
struct D2IntRange_14028A6D0
{
    int nMin;                               // 0x00
    int nMax;                               // 0x04
};
struct D2PropertyChoice_14028A6D0
{
    int nPropertyCode;                      // 0x00
    D2IntRange_14028A6D0 tParam;        // 0x04
    int nMin;                               // 0x0C
    int nMax;                               // 0x10
    int nWeight;                            // 0x14
};
struct Input
{
    char unk0x00[8];
    D2PropertyChoice_14028A6D0 aChoices[8];   // 0x08
};
struct D2ChoiceCount_14028A6D0
{
    char unk0x00[8];
    D2IntRange_14028A6D0 tCount;        // 0x08
};
struct D2ApplyArgs_14028A6D0
{
    Input* pChoices;                        // 0x00
    int nType;                              // 0x08
    D2UnitStrc* pUnit;                      // 0x10
    D2UnitStrc* pItem;                      // 0x18
    const void* pMods;                      // 0x20
    int nIndex;                             // 0x28
    int nMode;                              // 0x2C
    D2ChoiceCount_14028A6D0* pCount;    // 0x30
    int nState;                             // 0x38
    int nFlags;                             // 0x3C
    void* pContext;                         // 0x40
};

struct WeightedPick_14028A6D0
{
    int index;                              // 0x00
    unsigned int total;                 // 0x04
};
struct WeightedPickArray_14028A6D0
{
    WeightedPick_14028A6D0* data;                             // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity : 63;       // 0x10
    unsigned long long notOwned : 1;
};
template <typename T, int N>
struct FixedArray_14028A6D0 : WeightedPickArray_14028A6D0
{
    alignas(T) char aStorage[N * sizeof(T)];    // 0x18

    __forceinline FixedArray_14028A6D0()
    {
        size = 0;
        data = reinterpret_cast<T*>(aStorage);
        capacity = N;
        notOwned = 1;
    }
    __forceinline ~FixedArray_14028A6D0()
    {
        if (!notOwned)
        {
            T* pOld = data;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    __forceinline void Erase(T* pItem)
    {
        T* const pNext = pItem + 1;
        memmove(pItem, pNext, (end() - pNext) * sizeof(T));
        --size;
    }
    __forceinline T* begin() { return data; }
    __forceinline T* end() { return data + size; }
};

int sub_0000000140289FF0(Input* input, WeightedPickArray_14028A6D0* out);   // 0x0000000140289FF0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140287710(void* pArg1, int nArg2, int nArg3);   // 0x0000000140287710
void sub_000000014028A490(int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem, const void* pMods, int nIndex, int nMode, const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext);   // 0x000000014028A490

__forceinline const int& Max_14028A6D0(const int& a, const int& b)
{
    return a < b ? b : a;
}
__forceinline int RollCount_14028A6D0(D2UnitStrc* const& pItem, const D2IntRange_14028A6D0& tRange)
{
    if (tRange.nMin != tRange.nMax)
        return sub_0000000140287710(pItem, tRange.nMin, tRange.nMax);
    return Max_14028A6D0(tRange.nMin, 1);
}
// The first entry whose running y lies above the roll.
__forceinline WeightedPick_14028A6D0* FindEntry_14028A6D0(WeightedPick_14028A6D0* pFirst, WeightedPick_14028A6D0* pLast, unsigned int nRoll)
{
    while (pFirst != pLast)
    {
        WeightedPick_14028A6D0* const pMiddle = pFirst + (pLast - pFirst) / 2;
        const bool bBelow = nRoll < pMiddle->total;
        pLast = bBelow ? pMiddle : pLast;
        WeightedPick_14028A6D0* const pNext = pMiddle + 1;
        pFirst = bBelow ? pFirst : pNext;
    }
    return pFirst;
}

// Applies a rolled number of the weighted properties to an item, each at most once: what was drawn leaves the list.
// 0x000000014028A6D0
void sub_000000014028A6D0(D2ApplyArgs_14028A6D0* pArgs)
{
    FixedArray_14028A6D0<WeightedPick_14028A6D0, 8> aEntries;
    unsigned int nTotal = sub_0000000140289FF0(pArgs->pChoices, &aEntries);
    const unsigned int nCount = RollCount_14028A6D0(pArgs->pItem, pArgs->pCount->tCount);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (aEntries.size == 0 || nTotal == 0)
            break;
        const unsigned int nRoll = sub_0000000140287710(pArgs->pItem, 0, nTotal - 1);
        WeightedPick_14028A6D0* pEntry = FindEntry_14028A6D0(aEntries.begin(), aEntries.end(), nRoll);
        if (pEntry == aEntries.end())
            pEntry = aEntries.end() - 1;
        if ((unsigned int)pEntry->index < 8)
        {
            const D2PropertyChoice_14028A6D0& tChoice = pArgs->pChoices->aChoices[(unsigned int)pEntry->index];
            D2PropertyStrc tProperty = {};
            tProperty.nPropertyCode = tChoice.nPropertyCode;
            tProperty.nMin = tChoice.nMin;
            tProperty.nMax = tChoice.nMax;
            tProperty.nLayer = tChoice.tParam.nMin != tChoice.tParam.nMax
                ? sub_0000000140287710(pArgs->pItem, tChoice.tParam.nMin, tChoice.tParam.nMax)
                : tChoice.tParam.nMin;
            sub_000000014028A490(pArgs->nType, pArgs->pUnit, pArgs->pItem, pArgs->pMods, pArgs->nIndex, pArgs->nMode, &tProperty, pArgs->nState, pArgs->nFlags, pArgs->pContext);
        }
        const D2PropertyChoice_14028A6D0& tDrawn = pArgs->pChoices->aChoices[(unsigned int)pEntry->index];
        for (WeightedPick_14028A6D0* pNext = pEntry + 1; pNext != aEntries.end(); ++pNext)
            pNext->total -= tDrawn.nWeight;
        nTotal -= tDrawn.nWeight;
        aEntries.Erase(pEntry);
    }
}
