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
struct D2IntRange_14028A970
{
    int nMin;                               // 0x00
    int nMax;                               // 0x04
};
struct D2PropertyChoice_14028A970
{
    int nPropertyCode;                      // 0x00
    D2IntRange_14028A970 tParam;        // 0x04
    int nMin;                               // 0x0C
    int nMax;                               // 0x10
    int nWeight;                            // 0x14
};
struct Input
{
    char unk0x00[8];
    D2PropertyChoice_14028A970 aChoices[8];   // 0x08
};
struct D2ChoiceCount_14028A970
{
    char unk0x00[8];
    D2IntRange_14028A970 tCount;        // 0x08
};
struct D2ApplyArgs_14028A970
{
    Input* pChoices;                        // 0x00
    int nType;                              // 0x08
    D2UnitStrc* pUnit;                      // 0x10
    D2UnitStrc* pItem;                      // 0x18
    const void* pMods;                      // 0x20
    int nIndex;                             // 0x28
    int nMode;                              // 0x2C
    D2ChoiceCount_14028A970* pCount;    // 0x30
    int nState;                             // 0x38
    int nFlags;                             // 0x3C
    void* pContext;                         // 0x40
};

struct Pair
{
    int index;                              // 0x00
    unsigned int y;                     // 0x04
};
struct Array
{
    Pair* data;                             // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity : 63;       // 0x10
    unsigned long long notOwned : 1;
};
template <typename T, int N>
struct FixedArray_14028A970 : Array
{
    alignas(T) char aStorage[N * sizeof(T)];    // 0x18

    __forceinline FixedArray_14028A970()
    {
        size = 0;
        data = reinterpret_cast<T*>(aStorage);
        capacity = N;
        notOwned = 1;
    }
    __forceinline ~FixedArray_14028A970()
    {
        if (!notOwned)
        {
            T* pOld = data;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    __forceinline T* begin() { return data; }
    __forceinline T* end() { return data + size; }
};

int sub_0000000140289FF0(Input* input, Array* out);   // 0x0000000140289FF0
int sub_0000000140287710(void* pArg1, int nArg2, int nArg3);   // 0x0000000140287710
void sub_000000014028A490(int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem, const void* pMods, int nIndex, int nMode, const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext);   // 0x000000014028A490

__forceinline const int& Max_14028A970(const int& a, const int& b)
{
    return a < b ? b : a;
}
__forceinline int RollCount_14028A970(D2UnitStrc* const& pItem, const D2IntRange_14028A970& tRange)
{
    if (tRange.nMin != tRange.nMax)
        return sub_0000000140287710(pItem, tRange.nMin, tRange.nMax);
    return Max_14028A970(tRange.nMin, 1);
}
// The first entry whose running y lies above the roll.
__forceinline Pair* FindEntry_14028A970(Pair* pFirst, Pair* pLast, unsigned int nRoll)
{
    while (pFirst != pLast)
    {
        Pair* const pMiddle = pFirst + (pLast - pFirst) / 2;
        const bool bBelow = nRoll < pMiddle->y;
        pLast = bBelow ? pMiddle : pLast;
        Pair* const pNext = pMiddle + 1;
        pFirst = bBelow ? pFirst : pNext;
    }
    return pFirst;
}

// Applies a rolled number of the weighted properties to an item; one that was drawn already does nothing when it's drawn again.
// 0x000000014028A970
void sub_000000014028A970(D2ApplyArgs_14028A970* pArgs)
{
    FixedArray_14028A970<Pair, 8> aEntries;
    const unsigned int nTotal = sub_0000000140289FF0(pArgs->pChoices, &aEntries);
    const unsigned int nCount = RollCount_14028A970(pArgs->pItem, pArgs->pCount->tCount);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (aEntries.size == 0 || nTotal == 0)
            break;
        const unsigned int nRoll = sub_0000000140287710(pArgs->pItem, 0, nTotal - 1);
        Pair* pEntry = FindEntry_14028A970(aEntries.begin(), aEntries.end(), nRoll);
        if (pEntry == aEntries.end())
            pEntry = aEntries.end() - 1;
        if ((unsigned int)pEntry->index < 8)
        {
            const D2PropertyChoice_14028A970& tChoice = pArgs->pChoices->aChoices[(unsigned int)pEntry->index];
            D2PropertyStrc tProperty = {};
            tProperty.nPropertyCode = tChoice.nPropertyCode;
            tProperty.nMin = tChoice.nMin;
            tProperty.nMax = tChoice.nMax;
            tProperty.nLayer = tChoice.tParam.nMin != tChoice.tParam.nMax
                ? sub_0000000140287710(pArgs->pItem, tChoice.tParam.nMin, tChoice.tParam.nMax)
                : tChoice.tParam.nMin;
            sub_000000014028A490(pArgs->nType, pArgs->pUnit, pArgs->pItem, pArgs->pMods, pArgs->nIndex, pArgs->nMode, &tProperty, pArgs->nState, pArgs->nFlags, pArgs->pContext);
        }
        pEntry->index = -1;
    }
}
