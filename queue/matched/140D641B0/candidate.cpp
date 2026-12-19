struct Allocator_140D641B0;
struct AllocatorVtbl_140D641B0
{
    void* pSlot0;
    void* (*Alloc)(Allocator_140D641B0* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_140D641B0
{
    AllocatorVtbl_140D641B0* pVtbl;
};
Allocator_140D641B0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator slot is read into a register before the call, which a C++ virtual call does not give

struct Object_140D60D20;
void sub_0000000140D60D20(Object_140D60D20* pThis);   // 0x0000000140D60D20

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417A2FE0[];   // 0x00000001417A2FE0

struct Vector_140D641B0
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10
};
struct Shared_140D641B0
{
    void* p00;                              // 0x00
    Vector_140D641B0 tVector;               // 0x08
    char unk0x20[0x28 - 0x20];
    int n28;                                // 0x28
};
struct Bound_140D641B0
{
    void* p00;                              // 0x00
    Shared_140D641B0 tShared;               // 0x08
};
struct Event_140D641B0
{
    void** pVTable;                         // 0x00
    Bound_140D641B0 tBound;                 // 0x08
};
struct Holder_140D641B0
{
    unsigned long long nStorage;            // 0x00 the heap pointer with bit 0 set
};

__forceinline void MoveVector_140D641B0(Vector_140D641B0* pTo, Vector_140D641B0* pFrom)
{
    pTo->pFirst = pFrom->pFirst;
    pFrom->pFirst = nullptr;
    pTo->pLast = pFrom->pLast;
    pTo->pEnd = pFrom->pEnd;
    pFrom->pLast = nullptr;
    pFrom->pEnd = nullptr;
}

__forceinline void MoveShared_140D641B0(Shared_140D641B0* pTo, Shared_140D641B0* pFrom)
{
    pTo->p00 = pFrom->p00;
    MoveVector_140D641B0(&pTo->tVector, &pFrom->tVector);
    pTo->n28 = pFrom->n28;
}

__forceinline void MoveBound_140D641B0(Bound_140D641B0* pTo, Bound_140D641B0* pFrom)
{
    pTo->p00 = pFrom->p00;
    MoveShared_140D641B0(&pTo->tShared, &pFrom->tShared);
}

// Builds the callable holder: allocates the 0x40-byte callable, moves the bound object into it and releases what
// the moved-from object still holds.
// 0x0000000140D641B0
Holder_140D641B0* sub_0000000140D641B0(Holder_140D641B0* pThis, Bound_140D641B0* pFrom)
{
    pThis->nStorage = 1;
    Allocator_140D641B0* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(Allocator_140D641B0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    Event_140D641B0* pEvent = (Event_140D641B0*)pfnAlloc(pAllocator, 0x40, 0x10);
    if ((void*)pEvent != (void*)pThis)
        pThis->nStorage = (unsigned long long)pEvent | 1;
    pEvent->pVTable = g_0000000141717548;
    MoveBound_140D641B0(&pEvent->tBound, pFrom);
    pEvent->pVTable = g_00000001417A2FE0;
    sub_0000000140D60D20((Object_140D60D20*)&pFrom->tShared);
    return pThis;
}
