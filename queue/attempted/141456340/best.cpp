// iblis: std:c++17
struct _RTL_SRWLOCK_STUB;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct _RTL_SRWLOCK_STUB { void* p; };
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
__forceinline long Drop(volatile long* const pn) { return _InterlockedExchangeAdd(pn, -1); }
__forceinline bool Cas(volatile long* const pn, long& n, long nNew)
{
    const long nOld = _InterlockedCompareExchange(pn, nNew, n);
    if (nOld == n)
        return true;
    n = nOld;
    return false;
}
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    // Takes a use, unless the last one is gone.
    __forceinline bool TryAddUse()
    {
        long n = nUses;
        while (n != 0)
        {
            if (Cas(&nUses, n, n + 1))
                return true;
        }
        return false;
    }
    __forceinline bool Lock()
    {
        long n;
        do
        {
            n = nUses;
            if (n == 0)
                return false;
        } while (!Cas(&nUses, n, n + 1));
        return true;
    }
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
int sub_000000014144F570();   // 0x000000014144F570
__forceinline void Trace()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    char a10[0x18];

    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
};
struct StringHashTable_1412B8DF0;
StringHashTable_1412B8DF0* sub_0000000141457E00(StringHashTable_1412B8DF0* pMap, const StringHashTable_1412B8DF0* pOther);   // 0x0000000141457E00
struct Map_141456340
{
    char a00[0x20];

    __forceinline Map_141456340(const Map_141456340& t) { sub_0000000141457E00(reinterpret_cast<StringHashTable_1412B8DF0*>(this), reinterpret_cast<const StringHashTable_1412B8DF0*>(&t)); }
};
struct Request_141456340
{
    String_1400357E0 t00;                       // 0x00
    int n28;                                    // 0x28
    String_1400357E0 t30;                       // 0x30
    Map_141456340 t58;                          // 0x58
    String_1400357E0 t78;                       // 0x78
    int nA0;                                    // 0xa0
    bool bA4;                                   // 0xa4
    bool bA5;                                   // 0xa5
    String_1400357E0 tA8;                       // 0xa8

    static void* operator new(unsigned long long, void* p) { return p; }
    __forceinline Request_141456340(const Request_141456340& t) : t00(t.t00), n28(t.n28), t30(t.t30), t58(t.t58), t78(t.t78), nA0(t.nA0), bA4(t.bA4), bA5(t.bA5), tA8(t.tA8) {}
};
extern const char g_0000000141730938[];   // 0x0000000141730938

struct Counts_141456340
{
    const void* pVtbl;                          // 0x00
    long nUses;                                 // 0x08
    long nWeaks;                                // 0x0c

    __forceinline Counts_141456340() : nUses(1), nWeaks(1) {}
};
// A request and its counts in one piece of memory.
struct Block_141456340 : Counts_141456340
{
    Request_141456340 tObject;                  // 0x10

    __forceinline Block_141456340(const Request_141456340& t) : tObject((pVtbl = g_0000000141730938, t)) {}
    __forceinline Request_141456340* Get() { return &tObject; }
    static void* operator new(unsigned long long, void* p) noexcept { return p; }
};
struct Handler_141456340;
template <class T> struct Weak;
template <class T>
struct Shared
{
    T* pObject;                                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Shared() : pObject(nullptr), pRep(nullptr) {}
    __forceinline Shared(T* p, IRefCount* pCounts) : pObject(p), pRep(pCounts) {}
    __forceinline explicit Shared(IRefCount* p) : pObject(nullptr), pRep(p) { pObject = reinterpret_cast<T*>(pRep + 1); }
    __forceinline explicit Shared(Block_141456340* p) : pObject(p->Get()), pRep(reinterpret_cast<IRefCount*>(p)) {}
    __forceinline Shared(const Shared& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddUse())
            pObject = nullptr;
    }
    __forceinline Shared(Shared&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    __forceinline ~Shared()
    {
        if (pRep && Drop(&pRep->nUses) == 1)
        {
            IRefCount* const p = pRep;
            p->Destroy();
            const long nLeft = Drop(&p->nWeaks);
            if (nLeft - 1 == 0)
                pRep->DeleteThis();
        }
    }
};
template <class T>
struct Weak
{
    static void* operator new(unsigned long long, void* p) { return p; }
    __forceinline Weak() {}
    T* pObject;                                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Weak(const Shared<T>& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    __forceinline ~Weak()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
    __forceinline Shared<T> lock() const
    {
        Shared<T> t;
        IRefCount* const p = pRep;
        if (p && p->Lock())
        {
            t.pObject = pObject;
            t.pRep = p;
        }
        return t;
    }
};
struct Item_141456340
{
    Shared<Request_141456340> tRequest;         // 0x00
    Weak<Handler_141456340> tHandler;           // 0x10

    __forceinline Item_141456340(Block_141456340* p, const Shared<Handler_141456340>& tTo) : tRequest(p), tHandler(tTo) {}
    __forceinline Item_141456340(Request_141456340* pObject, Block_141456340* p, const Shared<Handler_141456340>& tTo) : tRequest(pObject, reinterpret_cast<IRefCount*>(p)), tHandler(tTo) {}
    __forceinline Item_141456340(Request_141456340* pObject, IRefCount* p, const Shared<Handler_141456340>& tTo) : tRequest(pObject, p), tHandler(tTo) {}
    __forceinline Item_141456340(Request_141456340& t, Block_141456340* p, const Shared<Handler_141456340>& tTo) : tRequest(&t, reinterpret_cast<IRefCount*>(p)), tHandler(tTo) {}
    __forceinline Item_141456340(Request_141456340* p, const Shared<Handler_141456340>& tTo) : tRequest(p, reinterpret_cast<IRefCount*>(p) - 1), tHandler(tTo) {}
    __forceinline Item_141456340(Block_141456340* p, const Shared<Handler_141456340>& tTo, Request_141456340* pObject) : tRequest(pObject, reinterpret_cast<IRefCount*>(p)), tHandler(tTo) {}

};
__forceinline Request_141456340* Pass(Request_141456340* p) { return p; }
__forceinline Shared<Handler_141456340> Copy(const Shared<Handler_141456340>& t) { return Shared<Handler_141456340>(t); }
__forceinline Shared<Handler_141456340> CopyOf(const Shared<Handler_141456340>& t, Request_141456340*) { return Shared<Handler_141456340>(t); }
struct Element_141457D50;
struct Vector_141457960
{
    char a00[0x18];

    void PushBack(Element_141457D50&& tValue);   // 0x0000000141457960
    __forceinline void Take(Block_141456340* p, const Shared<Handler_141456340>& tTo)
    {
        Request_141456340* const pObject = p->Get();
        PushBack(reinterpret_cast<Element_141457D50&&>(static_cast<Item_141456340&&>(Item_141456340(pObject, p, Shared<Handler_141456340>(tTo)))));
    }
    __forceinline void Append(Element_141457D50&& t) { PushBack(static_cast<Element_141457D50&&>(t)); }
};
__forceinline Block_141456340* Construct2(void* const p, const Request_141456340& t)
{
    Block_141456340* const pBlock = static_cast<Block_141456340*>(p);
    if (!pBlock)
        return pBlock;
    return new (pBlock) Block_141456340(t);
}
__forceinline Block_141456340* Construct3(void* const p, const Request_141456340& t)
{
    return p ? new (p) Block_141456340(t) : static_cast<Block_141456340*>(p);
}
__forceinline Block_141456340* Construct4(void* p, const Request_141456340& t)
{
    if (p)
        p = new (p) Block_141456340(t);
    return static_cast<Block_141456340*>(p);
}
__forceinline Block_141456340* Construct(void* const p, const Request_141456340& t)
{
    if (p)
        new (p) Block_141456340(t);
    return static_cast<Block_141456340*>(p);
}
__forceinline Shared<Request_141456340> Take(Block_141456340* p)
{
    return Shared<Request_141456340>(p->Get(), reinterpret_cast<IRefCount*>(p));
}
__forceinline Shared<Request_141456340> Take(Block_141456340* p, const Request_141456340& t)
{
    if (p)
        new (p) Block_141456340(t);
    return Shared<Request_141456340>(p->Get(), reinterpret_cast<IRefCount*>(p));
}
__forceinline Block_141456340* MakeBlock(const Request_141456340& t) { return Construct2(GetAllocator()->Allocate(sizeof(Block_141456340), 0x10), t); }
__forceinline Shared<Request_141456340> MakeRequest(const Request_141456340& t)
{
    Block_141456340* const p = Construct2(GetAllocator()->Allocate(sizeof(Block_141456340), 0x10), t);
    return Shared<Request_141456340>(p->Get(), reinterpret_cast<IRefCount*>(p));
}
struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Holder_1414560F0;
union TypeRef_1414560F0;
void sub_00000001414560F0(Holder_1414560F0* pThis, TypeRef_1414560F0* pType);   // 0x00000001414560F0
struct Target_141456340 { virtual void Destroy(bool bFree); };
// A value of any type: a small one in its place, || a tagged pointer to a larger one.
struct Any_141456340
{
    unsigned long long nWord;                   // 0x00
    char a08[0x20];

    __forceinline Any_141456340() : nWord(1) {}
    __forceinline Target_141456340* Get() { return nWord & 1 ? reinterpret_cast<Target_141456340*>(nWord & ~1ull) : reinterpret_cast<Target_141456340*>(&nWord); }
    __forceinline ~Any_141456340()
    {
        if (Target_141456340* const p = Get())
        {
            p->Destroy(false);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(&nWord));
        }
    }
};
struct Guard
{
    _RTL_SRWLOCK_STUB* pLock;

    __forceinline explicit Guard(_RTL_SRWLOCK_STUB& t)  { AcquireSRWLockExclusive(&t); pLock = &t; }
    __forceinline Guard() : pLock(nullptr) {}
    __forceinline Guard(Guard&& t) : pLock(t.pLock) { t.pLock = nullptr; }
    __forceinline void Enter(_RTL_SRWLOCK_STUB& t) { AcquireSRWLockExclusive(&t); pLock = &t; }
    __forceinline ~Guard() { ReleaseSRWLockExclusive(pLock); }
};
__forceinline Guard MakeGuard(_RTL_SRWLOCK_STUB& t) { return Guard(t); }
struct Queue_141456340
{
    void* p00;                                  // 0x00
    _RTL_SRWLOCK_STUB tLock;                    // 0x08
    char a10[0x30];
    Vector_141457960 aItems;                    // 0x40

    void sub_0000000141456340(const Request_141456340& tRequest, const Weak<Handler_141456340>& tHandler);
};
// Puts a copy of a request in the queue for a handler that is still there, and clears the handler's last result.
// 0x0000000141456340
void Queue_141456340::sub_0000000141456340(const Request_141456340& tRequest, const Weak<Handler_141456340>& tHandler)
{
    Trace();
    const Shared<Handler_141456340> tTo(tHandler.lock());
    if (tTo.pObject)
    {
        const Guard tGuard(tLock);
        aItems.Take(MakeBlock(tRequest), tTo);
        Any_141456340 tNone;
        sub_00000001414560F0(reinterpret_cast<Holder_1414560F0*>(tTo.pObject), reinterpret_cast<TypeRef_1414560F0*>(&tNone.nWord));
    }
}
