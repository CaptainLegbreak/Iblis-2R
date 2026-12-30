// iblis: std:c++17
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    __forceinline void ReleaseWeak()
    {
        volatile long* const pn = &nWeaks;
        long nLeft = _InterlockedExchangeAdd(pn, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};
template <class T>
struct Shared
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    __forceinline Shared(Shared&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
};
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
struct Object_141471690
{
    char a[0x20];

    __forceinline Object_141471690() {}
    __forceinline void Init(void* pFirst, void* pSecond, Shared<void> tA, Shared<void> tB, Shared<void> tC)
    {
        IRefCount* const pA = tA.pRep;
        IRefCount* const pB = tB.pRep;
        sub_0000000141471690(pFirst, pSecond, tA, tB, tC);
        if (pA)
            pA->Release();
        if (pB)
            pB->Release();
        if (tC.pRep && _InterlockedExchangeAdd(&tC.pRep->nUses, -1) == 1)
        {
            IRefCount* const p = tC.pRep;
            p->Destroy();
            volatile long* const pn = &p->nWeaks;
            long nLeft = _InterlockedExchangeAdd(pn, -1);
            if (nLeft - 1 == 0)
                tC.pRep->DeleteThis();
        }
    }
    __declspec(noalias) void sub_0000000141471690(void* pFirst, void* pSecond, const Shared<void>& tA, const Shared<void>& tB, const Shared<void>& tC);   // 0x0000000141471690
};
struct Counts
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0c

    __forceinline Counts() { nUses = 1; nWeaks = 1; pVtbl = g_0000000141645AF8; }
};
template<class T> __forceinline T&& Move(T& t) { return static_cast<T&&>(t); }
// The make_shared control block: counts, then the object in place.
struct Block_14145B820 : Counts
{
    Object_141471690 tObject;               // 0x10

    Block_14145B820(void* pFirst, void* pSecond, Shared<void>& tA, Shared<void>& tB, Shared<void>& tC);
};

// Builds the object in its control block, handing over three shared pointers.
// 0x000000014145B820
Block_14145B820::Block_14145B820(void* pFirst, void* pSecond, Shared<void>& tA, Shared<void>& tB, Shared<void>& tC)
    : Counts()
{
    tObject.Init(pFirst, pSecond, Move(tA), Move(tB), Move(tC));
}
