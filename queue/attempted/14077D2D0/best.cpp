// Assigns a span of shared-reference slots to a small array that keeps its first 4 slots inside itself: unless the
// span is the array's own storage, releases every slot, empties the array, grows it when the span is larger, sets
// the count and copy-constructs each slot (taking a reference).
#include <new>
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Shared_14077D2D0
{
    void* pVtbl;
    volatile long nRefs;                    // 0x08
};

struct Slot_14077D2D0
{
    Shared_14077D2D0* pShared;              // 0x00
    int n08;                                // 0x08

    Slot_14077D2D0(const Slot_14077D2D0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
        n08 = other.n08;
    }
};

struct Span_14077D2D0
{
    Slot_14077D2D0* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
};

void sub_000000014077D500(void* pData, int nFirst, unsigned int nCount);   // 0x000000014077D500

// A growable array that keeps its first 4 elements inside itself.
struct SmallArray_14077D620
{
    struct Element
    {
        unsigned char aData[0x10];
    };
    struct Heap
    {
        Element* pElements;                 // 0x08
        unsigned int nCapacity;             // 0x10
    };
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Heap tHeap;                         // 0x08
        unsigned char aInline[4 * sizeof(Element) + 7];
    };

    Slot_14077D2D0* Data() { return (int)nCountAndFlag < 0 ? (Slot_14077D2D0*)tHeap.pElements : (Slot_14077D2D0*)(((unsigned long long)aInline + 7) & ~7ull); }
    bool sub_000000014077D620(unsigned int nNew);   // 0x000000014077D620
    void SetCount(unsigned int n) { nCountAndFlag = (nCountAndFlag & 0x80000000) | n; }
    void Assign(const Span_14077D2D0* pOther);
};

// 0x000000014077D2D0
void SmallArray_14077D620::Assign(const Span_14077D2D0* pOther)
{
    if (pOther->pData == Data())
        return;
    sub_000000014077D500(Data(), 0, nCountAndFlag & 0x7FFFFFFF);
    nCountAndFlag &= 0x80000000;
    if (!pOther->pData)
        return;
    const unsigned int nCount = pOther->nCount;
    if (!nCount)
        return;
    const unsigned char bHeap = (unsigned char)(nCountAndFlag >> 31);
    const unsigned int nCapacity = bHeap ? tHeap.nCapacity : 4;
    if (nCount > nCapacity)
    {
        if (!sub_000000014077D620(nCount))
            return;
        SetCount(nCount);
    }
    SetCount(nCount);
    Slot_14077D2D0* pDest = Data();
    for (unsigned int i = 0; i < nCount; ++i)
        new (&pDest[i]) Slot_14077D2D0(pOther->pData[i]);
}
