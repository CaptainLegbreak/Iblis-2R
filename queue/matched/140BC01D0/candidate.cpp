extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The inlined operator delete.
inline void FreeMemory(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
    {
        pAllocator->Free(pMemory);
    }
}

struct Shared_140BC01D0
{
    void* p00;                              // 0x00
    long nRefs;                             // 0x08
};

// Drops one reference and frees the object when it was the last; returns the references left.
// 0x0000000140BC01D0
long sub_0000000140BC01D0(Shared_140BC01D0* pShared)
{
    long nRefs = _InterlockedExchangeAdd(&pShared->nRefs, -1) - 1;
    if (nRefs == 0)
    {
        FreeMemory(pShared);
    }

    return nRefs;
}
