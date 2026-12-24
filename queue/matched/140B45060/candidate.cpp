extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct D2Object140B44940Strc;
void sub_0000000140B44940(D2Object140B44940Strc** ppObject);   // 0x0000000140B44940

struct Shared_140B45060
{
    void* pUnknown00;                       // 0x00
    D2Object140B44940Strc* pSecond;         // 0x08
    D2Object140B44940Strc* pFirst;          // 0x10
    long nRefCount;                         // 0x18

    ~Shared_140B45060()
    {
        if (pFirst)
            sub_0000000140B44940(&pFirst);
        if (pSecond)
            sub_0000000140B44940(&pSecond);
    }
    void operator delete(void* pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
};

// Drops one reference; the last one destroys the block (releasing its two held objects) and frees it. Returns the count left.
// 0x0000000140B45060
int sub_0000000140B45060(Shared_140B45060* pShared)
{
    int nLeftLocal = _InterlockedExchangeAdd(&pShared->nRefCount, -1) - 1;
    int& nLeft = nLeftLocal;
    if (nLeft == 0)
        delete pShared;
    return nLeft;
}
