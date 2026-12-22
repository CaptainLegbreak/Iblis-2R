// iblis: eh:sc
// Scalar deleting destructor: deletes the shared block it holds and lets go of its two buffers.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        _ReadWriteBarrier();   // non-original: keeps the two stores in this order
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0

struct FreeTable_140B24CF0
{
    void* aSlots[4];
    void (*pfnFree)(IAllocator_415AEB00* pThis, void* pMemory);
};

struct Buffer_140B24CF0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_140B24CF0(Buffer_140B24CF0* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void (*pfnFree)(IAllocator_415AEB00*, void*) = (*(FreeTable_140B24CF0**)pAllocator)->pfnFree;
        pfnFree(pAllocator, pMemory);
    }
}

extern const char g_0000000141776B08[];   // 0x0000000141776B08
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
IAllocator* sub_0000000140B2F0D0() noexcept;   // 0x0000000140B2F0D0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Counted_140B24CF0
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
};
struct Block_140B24CF0
{
    void* p00;                              // 0x00
    Counted_140B24CF0* pCounted;          // 0x08
    char unk0x10[8];
    IAllocator* pAllocator;                 // 0x18
    void* pData;                            // 0x20
    char unk0x28[8];
    union
    {
        unsigned char bBorrowed : 1;        // 0x30, set when the memory is not owned
        unsigned long long nSecondAllocator;
    };
    void* pSecondData;                      // 0x38

    void Destroy()
    {
        if (!bBorrowed)
            ((IAllocator*)(nSecondAllocator & ~1ull))->Free(pSecondData);
        pAllocator->Free(pData);
        Counted_140B24CF0* p = pCounted;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
            p->DeleteThis();
    }
};

struct Object_140B24CF0
{
    const void* pVtbl;                      // 0x00
    Block_140B24CF0* pBlock;              // 0x08
    Buffer_140B24CF0 tFirst;              // 0x10
    char unk0x28[0x68];
    Buffer_140B24CF0 tSecond;             // 0x90

    void Destroy() noexcept
    {
        pVtbl = g_0000000141776B08;
        Block_140B24CF0* p = pBlock;
        if (p)
        {
            IAllocator* pAllocator = sub_0000000140B2F0D0();
            p->Destroy();
            pAllocator->Free(p);
        }
        Release_140B24CF0(&tSecond);
        Release_140B24CF0(&tFirst);
    }
};

// 0x0000000140B24CF0
Object_140B24CF0* sub_0000000140B24CF0(Object_140B24CF0* pObject, unsigned int nFlags) noexcept
{
    pObject->Destroy();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
