// 0x00000001408AF5B0  reserves 0x400 entries in a manager's lookup table and its vector of 0x250-byte records.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator_1408AF5B0;
typedef void* (*AllocFn_1408AF5B0)(IAllocator_1408AF5B0* pThis, unsigned long long nSize, unsigned long long nAlign);
struct IAllocatorVtbl_1408AF5B0
{
    void* pfnSlot0;
    AllocFn_1408AF5B0 pfnAlloc;     // 0x08
};
struct IAllocator_1408AF5B0
{
    IAllocatorVtbl_1408AF5B0* pVtbl;
};
IAllocator_1408AF5B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs this unit declares it on its own view of the same types

struct Element_1408AF5B0
{
    char aData[0x250];
};

struct Vector_1408AF5B0
{
    Element_1408AF5B0* pBegin;      // 0x00
    Element_1408AF5B0* pEnd;        // 0x08
    Element_1408AF5B0* pCapacity;   // 0x10
};

struct Owner_1408AF5B0
{
    char pad0x00[0x20];
    char aTable[0x18];              // 0x20
    Vector_1408AF5B0 tVector;       // 0x38
};

struct Registry_1401B19B0
{
    static Owner_1408AF5B0* Assure();   // 0x00000001401B19B0
    // iblis: differs the call here passes no registry, and the result is this file's own view of the pool
};
void sub_00000001405A2EB0(void* pTable, int nCount);   // 0x00000001405A2EB0
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001405C0740(Element_1408AF5B0* pFirst, Element_1408AF5B0* pLast, Element_1408AF5B0* pDest);   // 0x00000001405C0740
void sub_00000001405BB550(Vector_1408AF5B0* pVector, Element_1408AF5B0* pNew, long long nSize, long long nCapacity);   // 0x00000001405BB550
// iblis: differs this unit declares it on its own view of the same types

// 0x00000001408AF5B0
void sub_00000001408AF5B0()
{
    Owner_1408AF5B0* pOwner = Registry_1401B19B0::Assure();
    sub_00000001405A2EB0(pOwner->aTable, 0x400);
    Vector_1408AF5B0* pVector = &pOwner->tVector;
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < 0x400)
    {
        long long nSize = pVector->pEnd - pVector->pBegin;
        IAllocator_1408AF5B0* pAllocator = sub_00000001406DC3E0();
        AllocFn_1408AF5B0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Element_1408AF5B0* pNew = (Element_1408AF5B0*)pfnAlloc(pAllocator, 0x400 * sizeof(Element_1408AF5B0), 8);
        sub_00000001405C0740(pVector->pBegin, pVector->pEnd, pNew);
        // non-original: two compiler barriers, which give the original order of the allocation call's arguments
        _ReadWriteBarrier();
        _ReadWriteBarrier();
        sub_00000001405BB550(pVector, pNew, nSize, 0x400);
    }
}
