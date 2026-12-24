struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60


typedef void (*FreeFn_140BA94C0)(IAllocator_415AEB00* pAllocator, void* pMemory);
struct AllocatorVtbl_140BA94C0 { void* apSlots[4]; FreeFn_140BA94C0 pfnFree; };

// The allocator seen through its vtable, with the free slot called on the object it was read from.
struct AllocatorRef_140BA94C0
{
    IAllocator_415AEB00* pAllocator;
    AllocatorVtbl_140BA94C0* pVtbl;
    AllocatorRef_140BA94C0(IAllocator_415AEB00* p) : pAllocator(p), pVtbl(*(AllocatorVtbl_140BA94C0**)p) {}
    void Free(void* pMemory) { pVtbl->pfnFree(pAllocator, pMemory); }
};

union Tagged_140BA94C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140BA94C0
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's clear (the same clear as sub_000000014005EF70, inlined here): destroys the held object, frees heap storage
// through the engine allocator and resets the slot to the empty tag.
inline void ClearHeld(Tagged_140BA94C0* pTagged)
{
    Held_140BA94C0* pHeld = pTagged->bHeap ? (Held_140BA94C0*)(pTagged->nValue & ~1ull) : (Held_140BA94C0*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        if (pTagged->bHeap)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            AllocatorRef_140BA94C0 tAllocator(pAllocator);
            tAllocator.Free(pTagged->bHeap ? (void*)(pTagged->nValue & ~1ull) : (void*)pTagged);
        }
        pTagged->nValue = 1;
    }
}

struct Target_140BA94C0
{
    char aPad00[0x18];
    Tagged_140BA94C0 tTagged;   // 0x18
};

struct Node_140BA94C0
{
    char aPad00[0x8];
    Target_140BA94C0* pTarget;  // 0x08
    char aPad10[0x20];
    long long nKey;             // 0x30
};

struct Entry_140BA94C0
{
    Node_140BA94C0* pNode;      // 0x00
    void* pUnused08;            // 0x08
};

struct Owner_140BA94C0
{
    char aPad0000[0xEEC0];
    Entry_140BA94C0* pEntries;  // 0xEEC0
    long long nEntries;         // 0xEEC8
};

// Clears the held object of every entry whose node carries the key; returns whether any node matched.
// 0x0000000140BA94C0
bool sub_0000000140BA94C0(Owner_140BA94C0* pOwner, long long nKey)
{
    bool bFound = false;
    Entry_140BA94C0* pEnd = pOwner->pEntries + pOwner->nEntries;
    for (Entry_140BA94C0* pEntry = pOwner->pEntries; pEntry != pEnd; ++pEntry)
    {
        Node_140BA94C0* pNode = pEntry->pNode;
        if (pNode && pNode->nKey == nKey)
        {
            bFound = true;
            Target_140BA94C0* pTarget = pNode->pTarget;
            if (pTarget)
                ClearHeld(&pTarget->tTagged);
        }
    }
    return bFound;
}
