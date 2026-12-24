struct Allocator_140CDFF50;
struct AllocatorVtbl_140CDFF50
{
    void* pSlot0;
    void* (*Alloc)(Allocator_140CDFF50* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_140CDFF50
{
    AllocatorVtbl_140CDFF50* pVtbl;
};
Allocator_140CDFF50* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator slot is read into a register before the call, which a C++ virtual call does not give

struct Object_140CDCAC0;
void sub_0000000140CDCAC0(Object_140CDCAC0* pThis);   // 0x0000000140CDCAC0

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B5A40[];   // 0x00000001416B5A40

struct Vector_140CDFF50
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10
};
struct Shared_140CDFF50
{
    void* p00;                              // 0x00
    Vector_140CDFF50 tVector;               // 0x08
    char unk0x20[0x28 - 0x20];
    int n28;                                // 0x28
};
struct Bound_140CDFF50
{
    void* p00;                              // 0x00
    Shared_140CDFF50 tShared;               // 0x08
};
struct Event_140CDFF50
{
    void** pVTable;                         // 0x00
    Bound_140CDFF50 tBound;                 // 0x08
};
struct Holder_140CDFF50
{
    unsigned long long nStorage;            // 0x00 the heap pointer with bit 0 set
};

__forceinline void MoveVector_140CDFF50(Vector_140CDFF50* pTo, Vector_140CDFF50* pFrom)
{
    pTo->pFirst = pFrom->pFirst;
    pFrom->pFirst = nullptr;
    pTo->pLast = pFrom->pLast;
    pTo->pEnd = pFrom->pEnd;
    pFrom->pLast = nullptr;
    pFrom->pEnd = nullptr;
}

__forceinline void MoveShared_140CDFF50(Shared_140CDFF50* pTo, Shared_140CDFF50* pFrom)
{
    pTo->p00 = pFrom->p00;
    MoveVector_140CDFF50(&pTo->tVector, &pFrom->tVector);
    pTo->n28 = pFrom->n28;
}

__forceinline void MoveBound_140CDFF50(Bound_140CDFF50* pTo, Bound_140CDFF50* pFrom)
{
    pTo->p00 = pFrom->p00;
    MoveShared_140CDFF50(&pTo->tShared, &pFrom->tShared);
}

// Builds the callable holder: allocates the 0x40-byte callable, moves the bound object into it and releases what
// the moved-from object still holds.
// 0x0000000140CDFF50
Holder_140CDFF50* sub_0000000140CDFF50(Holder_140CDFF50* pThis, Bound_140CDFF50* pFrom)
{
    pThis->nStorage = 1;
    Allocator_140CDFF50* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(Allocator_140CDFF50*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    Event_140CDFF50* pEvent = (Event_140CDFF50*)pfnAlloc(pAllocator, 0x40, 0x10);
    if ((void*)pEvent != (void*)pThis)
        pThis->nStorage = (unsigned long long)pEvent | 1;
    pEvent->pVTable = g_000000014162B7F8;
    MoveBound_140CDFF50(&pEvent->tBound, pFrom);
    pEvent->pVTable = g_00000001416B5A40;
    sub_0000000140CDCAC0((Object_140CDCAC0*)&pFrom->tShared);
    return pThis;
}
