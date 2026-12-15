struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0


typedef void (*FreeFn_140C24190)(IAllocator_415AEB00* pAllocator, void* pMemory);
struct AllocatorVtbl_140C24190 { void* apSlots[4]; FreeFn_140C24190 pfnFree; };

// The allocator seen through its vtable, with the free slot called on the object it was read from.
struct AllocatorRef_140C24190
{
    IAllocator_415AEB00* pAllocator;
    AllocatorVtbl_140C24190* pVtbl;
    AllocatorRef_140C24190(IAllocator_415AEB00* p) : pAllocator(p), pVtbl(*(AllocatorVtbl_140C24190**)p) {}
    void Free(void* pMemory) { pVtbl->pfnFree(pAllocator, pMemory); }
};

union Tagged_140C24190
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140C24190
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's clear (the same clear as sub_000000014005F1C0, inlined here): destroys the held object, frees heap storage
// through the engine allocator and resets the slot to the empty tag.
inline void ClearHeld(Tagged_140C24190* pTagged)
{
    Held_140C24190* pHeld = pTagged->bHeap ? (Held_140C24190*)(pTagged->nValue & ~1ull) : (Held_140C24190*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        if (pTagged->bHeap)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            AllocatorRef_140C24190 tAllocator(pAllocator);
            tAllocator.Free(pTagged->bHeap ? (void*)(pTagged->nValue & ~1ull) : (void*)pTagged);
        }
        pTagged->nValue = 1;
    }
}

struct Target_140C24190
{
    char aPad00[0x18];
    Tagged_140C24190 tTagged;   // 0x18
};

struct Node_140C24190
{
    char aPad00[0x8];
    Target_140C24190* pTarget;  // 0x08
    char aPad10[0x20];
    long long nKey;             // 0x30
};

struct Entry_140C24190
{
    Node_140C24190* pNode;      // 0x00
    void* pUnused08;            // 0x08
};

struct Owner_140C24190
{
    char aPad0000[0xEEC0];
    Entry_140C24190* pEntries;  // 0xEEC0
    long long nEntries;         // 0xEEC8
};

// Clears the held object of every entry whose node carries the key; returns whether any node matched.
// 0x0000000140C24190
bool sub_0000000140C24190(Owner_140C24190* pOwner, long long nKey)
{
    bool bFound = false;
    Entry_140C24190* pEnd = pOwner->pEntries + pOwner->nEntries;
    for (Entry_140C24190* pEntry = pOwner->pEntries; pEntry != pEnd; ++pEntry)
    {
        Node_140C24190* pNode = pEntry->pNode;
        if (pNode && pNode->nKey == nKey)
        {
            bFound = true;
            Target_140C24190* pTarget = pNode->pTarget;
            if (pTarget)
                ClearHeld(&pTarget->tTagged);
        }
    }
    return bFound;
}
