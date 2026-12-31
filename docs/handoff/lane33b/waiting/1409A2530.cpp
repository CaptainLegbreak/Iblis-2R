union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A piece of an upload buffer.
struct Slice_1409A2380
{
    unsigned long long handle;
    char* data;
    unsigned offset, size;
};
// What the tagged slot holds, in place or on the heap; slot 0 is its destructor.
struct Held_1409A2530
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(Slice_1409A2380*& pSlice, unsigned int& nFirst, unsigned int& nCount);
};
struct Function_1409A2530
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aBuffer[0x38];                     // 0x08

    __forceinline Held_1409A2530* Get()
    {
        return tTagged.bHeap ? (Held_1409A2530*)(tTagged.nValue & ~1ull) : (Held_1409A2530*)&tTagged;
    }
    __forceinline void operator()(Slice_1409A2380* pSlice, unsigned int nFirst, unsigned int nCount)
    {
        Get()->Invoke(pSlice, nFirst, nCount);
    }
    __forceinline ~Function_1409A2530()
    {
        Held_1409A2530* pHeld = Get();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};
struct Region_1409A2530
{
    unsigned int nSource;                   // 0x00
    unsigned int nTarget;                   // 0x04
    unsigned int nSize;                     // 0x08
};
struct ICommandList_1409A2530
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void CopyBuffer(unsigned long long nSource, void* pTarget, const Region_1409A2530* pRegion);
};
struct Context_1409A2380
{
    unsigned char a00[0x60];
    unsigned int capacity;                  // 0x60
};
struct Owner_1409A2380
{
    Context_1409A2380* context;             // 0x00
    void* current;                          // 0x08
};
Slice_1409A2380* Allocate(Owner_1409A2380* pThis, Slice_1409A2380* pSlice, unsigned size, unsigned alignment, unsigned int nLeast);   // 0x00000001409A2380
// iblis: differs the allocator is passed as a plain argument, so that the argument the original dropped can be counted

// Fills a buffer with a number of elements, one upload slice at a time; the callback writes the elements of each.
// Debug twin: 0x000000014327CB00
// 0x00000001409A2530
void sub_00000001409A2530(Owner_1409A2380* pOwner, ICommandList_1409A2530* pList, void* pTarget, unsigned int nOffset, unsigned int nElementSize, unsigned int nCount, Function_1409A2530 tFill)
{
    const unsigned int nMax = pOwner->context->capacity / nElementSize;
    unsigned int nFirst = 0;
    while (nFirst < nCount)
    {
        unsigned int nPart = nCount - nFirst;
        if (nPart > nMax)
            nPart = nMax;
        Slice_1409A2380 tSlice;
        Allocate(pOwner, &tSlice, nPart * nElementSize, 16, 0);
        tFill(&tSlice, nFirst, nPart);
        Region_1409A2530 tRegion;
        tRegion.nSource = tSlice.offset;
        tRegion.nTarget = nOffset + nElementSize * nFirst;
        tRegion.nSize = tSlice.size;
        pList->CopyBuffer(tSlice.handle, pTarget, &tRegion);
        nFirst += nPart;
    }
}
