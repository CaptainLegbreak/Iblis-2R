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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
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
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60

struct FreeTable_140AAAD40
{
    void* aSlots[4];
    void (*pfnFree)(IAllocator_415AEB00* pThis, void* pMemory);
};

struct Buffer_140AAAD40
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_140AAAD40(Buffer_140AAAD40* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void (*pfnFree)(IAllocator_415AEB00*, void*) = (*(FreeTable_140AAAD40**)pAllocator)->pfnFree;
        pfnFree(pAllocator, pMemory);
    }
}

extern const char g_00000001416898B0[];   // 0x00000001416898B0
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
IAllocator* sub_0000000140AB60C0() noexcept;   // 0x0000000140AB60C0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Counted_140AAAD40
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
};
struct Block_140AAAD40
{
    void* p00;                              // 0x00
    Counted_140AAAD40* pCounted;          // 0x08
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
        Counted_140AAAD40* p = pCounted;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
            p->DeleteThis();
    }
};

struct Object_140AAAD40
{
    const void* pVtbl;                      // 0x00
    Block_140AAAD40* pBlock;              // 0x08
    Buffer_140AAAD40 tFirst;              // 0x10
    char unk0x28[0x68];
    Buffer_140AAAD40 tSecond;             // 0x90

    void Destroy() noexcept
    {
        pVtbl = g_00000001416898B0;
        Block_140AAAD40* p = pBlock;
        if (p)
        {
            IAllocator* pAllocator = sub_0000000140AB60C0();
            p->Destroy();
            pAllocator->Free(p);
        }
        Release_140AAAD40(&tSecond);
        Release_140AAAD40(&tFirst);
    }
};

// 0x0000000140AAAD40
Object_140AAAD40* sub_0000000140AAAD40(Object_140AAAD40* pObject, unsigned int nFlags) noexcept
{
    pObject->Destroy();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
