struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
typedef void* (*AllocFn_0000000140D1B160)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140D1B160 { void* pSlot0; AllocFn_0000000140D1B160 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Element_140D1B220;

struct Grow_0000000140D1B220
{
    Element_140D1B220* pData;
    unsigned long long nSize;
    long long nCapacity;
};
void sub_0000000140D1B5C0(Grow_0000000140D1B220* pThis, Element_140D1B220* pDest);   // 0x0000000140D1B5C0

// Shrinks an owned buffer of 0x1E8-byte elements to the element count: moves them into a buffer of exactly that
// size, or frees the buffer when it is empty.
// 0x0000000140D1B160
void sub_0000000140D1B160(Grow_0000000140D1B220* pThis)
{
    const long long nCapacity = pThis->nCapacity;
    const unsigned long long nSize = pThis->nSize;
    if (nSize < (unsigned long long)(nCapacity & 0x7FFFFFFFFFFFFFFF) && nCapacity >= 0)
    {
        if (nSize)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            AllocFn_0000000140D1B160 pfnAlloc = (*(AllocatorVtbl_0000000140D1B160**)pAllocator)->pfnAlloc;
            Element_140D1B220* pData = (Element_140D1B220*)pfnAlloc(pAllocator, nSize * 0x1e8, 0x10);
            sub_0000000140D1B5C0(pThis, pData);
            pThis->pData = pData;
            pThis->nCapacity = pThis->nSize & 0x7FFFFFFFFFFFFFFF;
        }
        else
        {
            Element_140D1B220* pMemory = pThis->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pThis->pData = nullptr;
            pThis->nCapacity &= 0x8000000000000000;
        }
    }
}
