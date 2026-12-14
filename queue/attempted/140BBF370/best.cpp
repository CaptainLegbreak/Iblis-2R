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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct D2Object140BBEC50Strc;
void sub_0000000140BBEC50(D2Object140BBEC50Strc** ppObject);   // 0x0000000140BBEC50

struct Shared_140BBF370
{
    void* pUnknown00;                       // 0x00
    D2Object140BBEC50Strc* pSecond;         // 0x08
    D2Object140BBEC50Strc* pFirst;          // 0x10
    long nRefCount;                         // 0x18

    ~Shared_140BBF370()
    {
        if (pFirst)
            sub_0000000140BBEC50(&pFirst);
        if (pSecond)
            sub_0000000140BBEC50(&pSecond);
    }
    void operator delete(void* pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
};

// Drops one reference; the last one destroys the block (releasing its two held objects) and frees it. Returns the count left.
// 0x0000000140BBF370
int sub_0000000140BBF370(Shared_140BBF370* pShared)
{
    int nLeft = _InterlockedExchangeAdd(&pShared->nRefCount, -1) - 1;
    if (nLeft == 0)
        delete pShared;
    return nLeft;
}
