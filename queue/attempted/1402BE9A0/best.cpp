#include <new>
// iblis: std:c++17
#include <iso646.h>
// Moves an array of 96-byte elements into this one (whose storage is set up already). Heap storage the source owns
// is taken over; otherwise the elements are copied into our storage (a new block when ours is too small or not the
// fixed buffer).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1402BE9A0
{
    int aValues[19];                        // 0x00
    
};

__forceinline unsigned long long Distance(const Element_1402BE9A0* a, const Element_1402BE9A0* b) { return b - a; }
__forceinline Element_1402BE9A0* Copy(const Element_1402BE9A0* a, const Element_1402BE9A0* b, Element_1402BE9A0* o) { for (; a != b; ++a, ++o) *o = *a; return o; }
__forceinline void Copy2(const Element_1402BE9A0* const& a0, const Element_1402BE9A0* const& b, Element_1402BE9A0* const& o0) { const Element_1402BE9A0* a = a0; Element_1402BE9A0* o = o0; for (; a != b; ++a, ++o) *o = *a; }
struct Array_1402BE9A0
{
    Element_1402BE9A0* pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;  // 0x10
            unsigned long long bFixed : 1;      //      set: pData is storage the array does not own
        };
        unsigned long long nCapacityWord;       // 0x10
    };
};

// 0x00000001402BE9A0
void sub_00000001402BE9A0(Array_1402BE9A0* pThis, Array_1402BE9A0* pOther)
{
    if (!pOther->bFixed)
    {
        Element_1402BE9A0* ppData = pOther->pData;
        pThis->bFixed = 0;
        pThis->pData = ppData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = 0;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }
    pThis->nSize = 0;
    Element_1402BE9A0* ppBegin = pOther->pData;
    Element_1402BE9A0* ppEnd = ppBegin + pOther->nSize;
    unsigned long long nCount = ppEnd - ppBegin; Element_1402BE9A0* const ppEnd0 = ppEnd; Element_1402BE9A0* const ppBegin0 = ppBegin;
    Array_1402BE9A0* pTo = pThis;
    if (nCount > pTo->nCapacity or !pTo->bFixed)
    {
        pTo->pData = (Element_1402BE9A0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Element_1402BE9A0), 16);
        pTo->nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    Element_1402BE9A0* ppOut = pThis->pData;
    for (; ppBegin != ppEnd; ++ppBegin, ++ppOut)
        *ppOut = *ppBegin;
    pThis->nSize = nCount;
}
