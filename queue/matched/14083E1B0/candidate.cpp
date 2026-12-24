// 0x000000014083E1B0  reserves 0x400 entries in a manager's lookup table and its vector of 0x250-byte records.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator_14083E1B0;
typedef void* (*AllocFn_14083E1B0)(IAllocator_14083E1B0* pThis, unsigned long long nSize, unsigned long long nAlign);
struct IAllocatorVtbl_14083E1B0
{
    void* pfnSlot0;
    AllocFn_14083E1B0 pfnAlloc;     // 0x08
};
struct IAllocator_14083E1B0
{
    IAllocatorVtbl_14083E1B0* pVtbl;
};
IAllocator_14083E1B0* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs this unit declares it on its own view of the same types

struct Element_14083E1B0
{
    char aData[0x250];
};

struct Vector_14083E1B0
{
    Element_14083E1B0* pBegin;      // 0x00
    Element_14083E1B0* pEnd;        // 0x08
    Element_14083E1B0* pCapacity;   // 0x10
};

struct Owner_14083E1B0
{
    char pad0x00[0x20];
    char aTable[0x18];              // 0x20
    Vector_14083E1B0 tVector;       // 0x38
};

struct Registry_140174060
{
    static Owner_14083E1B0* Assure();   // 0x0000000140174060
    // iblis: differs the call here passes no registry, and the result is this file's own view of the pool
};
void sub_0000000140534580(void* pTable, int nCount);   // 0x0000000140534580
// iblis: differs this unit declares it on its own view of the same types
void sub_0000000140551CD0(Element_14083E1B0* pFirst, Element_14083E1B0* pLast, Element_14083E1B0* pDest);   // 0x0000000140551CD0
void sub_000000014054CA80(Vector_14083E1B0* pVector, Element_14083E1B0* pNew, long long nSize, long long nCapacity);   // 0x000000014054CA80
// iblis: differs this unit declares it on its own view of the same types

// 0x000000014083E1B0
void sub_000000014083E1B0()
{
    Owner_14083E1B0* pOwner = Registry_140174060::Assure();
    sub_0000000140534580(pOwner->aTable, 0x400);
    Vector_14083E1B0* pVector = &pOwner->tVector;
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < 0x400)
    {
        long long nSize = pVector->pEnd - pVector->pBegin;
        IAllocator_14083E1B0* pAllocator = sub_000000014066C7B0();
        AllocFn_14083E1B0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Element_14083E1B0* pNew = (Element_14083E1B0*)pfnAlloc(pAllocator, 0x400 * sizeof(Element_14083E1B0), 8);
        sub_0000000140551CD0(pVector->pBegin, pVector->pEnd, pNew);
        // non-original: two compiler barriers, which give the original order of the allocation call's arguments
        _ReadWriteBarrier();
        _ReadWriteBarrier();
        sub_000000014054CA80(pVector, pNew, nSize, 0x400);
    }
}
