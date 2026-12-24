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
    void Assign(const Span_14077D2D0* pOther);   // 0x000000014077D2D0
};


struct Owner_140F13860
{
    void* pOwned;                           // 0x00
    SmallArray_14077D620 tFirst;            // 0x08
    SmallArray_14077D620 tSecond;           // 0x58
    int nA8;                                // 0xA8

    Owner_140F13860(Owner_140F13860&& other);
};

inline void CopyInto_140F13860(SmallArray_14077D620& tTo, SmallArray_14077D620& tFrom)
{
    tTo.nCountAndFlag = 0;
    unsigned int nCount = tFrom.nCountAndFlag & 0x7FFFFFFF;
    Span_14077D2D0 tSpan;
    tSpan.pData = tFrom.Data();
    tSpan.nCount = nCount;
    tTo.Assign(&tSpan);
}

// Move constructor: takes the owned pointer, copies both slot arrays and the int.
// 0x0000000140F13860
Owner_140F13860::Owner_140F13860(Owner_140F13860&& other)
{
    pOwned = nullptr;
    pOwned = other.pOwned;
    other.pOwned = nullptr;
    CopyInto_140F13860(tFirst, other.tFirst);
    CopyInto_140F13860(tSecond, other.tSecond);
    nA8 = other.nA8;
}
