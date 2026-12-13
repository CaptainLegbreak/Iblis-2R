// Releases a tagged pointer (bit 0 set means it owns heap storage) to the default allocator and resets it to the empty tag.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeFn14005F1C0)(IAllocator_415AEB00* pAllocator, void* pMemory);
struct AllocatorVtbl14005F1C0 { void* apSlots[4]; FreeFn14005F1C0 pfnFree; };

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

// 0x000000014005F1C0
void sub_000000014005F1C0(Tagged14005F1C0* pTagged)
{
    if (pTagged->bHeap)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        FreeFn14005F1C0 pfnFree = (*(AllocatorVtbl14005F1C0**)pAllocator)->pfnFree;
        pfnFree(pAllocator, pTagged->bHeap ? (void*)(pTagged->nValue & ~1ull) : (void*)pTagged);
    }
    pTagged->nValue = 1;
}
