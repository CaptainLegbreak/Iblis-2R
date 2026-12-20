#include <stdint.h>

struct HeapStorage_1410419B0
{
    int* pData;
    unsigned int nCapacity;
};

struct SmallIntArray_1410419B0
{
    unsigned int nHeader;
    union
    {
        HeapStorage_1410419B0 tHeap;
        char aInline[16];
    };

    bool IsHeap() const { return (nHeader >> 31) != 0; }
    unsigned int Size() const { return nHeader & 0x7FFFFFFF; }
    int* InlineData() { return (int*)(((uintptr_t)aInline + 3) & ~(uintptr_t)3); }
    int* Data() { return ((int)nHeader < 0) ? tHeap.pData : InlineData(); }
    void Swap(SmallIntArray_1410419B0* b);
};

template <typename T>
static inline void SwapValues(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// 0x00000001410419B0
void SmallIntArray_1410419B0::Swap(SmallIntArray_1410419B0* b)
{
    SmallIntArray_1410419B0* a = this;
    bool bHeapA = a->IsHeap();
    bool bHeapB = b->IsHeap();
    if (bHeapA && bHeapB)
    {
        SwapValues(a->nHeader, b->nHeader);
        SwapValues(a->tHeap.pData, b->tHeap.pData);
        SwapValues(a->tHeap.nCapacity, b->tHeap.nCapacity);
    }
    else if (!bHeapA && !bHeapB)
    {
        int* pA = a->Data();
        int* pB = b->Data();
        unsigned int nCount = a->Size() > b->Size() ? a->Size() : b->Size();
        SwapValues(a->nHeader, b->nHeader);
        for (unsigned int i = 0; i < nCount; ++i)
            SwapValues(pA[i], pB[i]);
    }
    else
    {
        SmallIntArray_1410419B0* pInline = bHeapA ? b : a;
        SmallIntArray_1410419B0* pHeap = bHeapA ? a : b;
        HeapStorage_1410419B0 tSaved = pHeap->tHeap;
        int* pSrc = pInline->Data();
        int* pDst = pHeap->InlineData();
        unsigned int nCount = pInline->Size();
        for (unsigned int i = 0; i < nCount; ++i)
            pDst[i] = pSrc[i];
        SwapValues(a->nHeader, b->nHeader);
        pInline->tHeap = tSaved;
    }
}
