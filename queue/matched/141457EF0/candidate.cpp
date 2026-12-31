// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nValue, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    // Takes a use, unless the last one is gone.
    __forceinline bool TryAddRef()
    {
        long n = nUses;
        while (n)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nSeen == n)
                return true;
            n = nSeen;
        }
        return false;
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
template <class T>
__forceinline void Exchange(T& a, T& b)
{
    T const t = a;
    a = b;
    b = t;
}
struct Shared
{
    void* pObject;                              // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Shared() : pObject(nullptr), pRep(nullptr) {}
    __forceinline Shared(const Shared& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddRef())
            pObject = nullptr;
    }
    __forceinline Shared(Shared&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    __forceinline Shared& operator=(Shared&& t)
    {
        Shared tTaken(static_cast<Shared&&>(t));
        Exchange(pObject, tTaken.pObject);
        Exchange(pRep, tTaken.pRep);
        return *this;
    }
    __forceinline ~Shared()
    {
        IRefCount* const p = pRep;
        if (p)
            p->Release();
    }
};
struct Weak
{
    void* pObject;                              // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Weak() : pObject(nullptr), pRep(nullptr) {}
    __forceinline Weak(Weak&& t) : pObject(t.pObject), pRep(t.pRep) { t.pRep = nullptr; }
    __forceinline Weak& operator=(Weak&& t)
    {
        Weak tTaken(static_cast<Weak&&>(t));
        Exchange(pObject, tTaken.pObject);
        Exchange(pRep, tTaken.pRep);
        return *this;
    }
    __forceinline ~Weak()
    {
        IRefCount* const p = pRep;
        if (p)
            p->ReleaseWeak();
    }
};
// What starting gives back: the owner, which may go away, and the thing itself (a tuple keeps its first member last).
struct Started_1414582A0
{
    Weak tOwner;                                // 0x00
    Shared tObject;                             // 0x10
};
struct Member_14146B400
{
    char a00[0x80];

    Member_14146B400(void* pOptions);   // 0x000000014146B400
};
int sub_000000014144F570();   // 0x000000014144F570
__forceinline void Log_141457EF0()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
extern const char g_0000000141730A30[];   // 0x0000000141730A30

struct Object_141457EF0
{
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
    Shared tOptions;                            // 0x18
    Member_14146B400 t28;                       // 0x28
    void* pA8;                                  // 0xa8
    void* pB0;                                  // 0xb0
    void* pB8;                                  // 0xb8
    void* pC0;                                  // 0xc0
    void* pC8;                                  // 0xc8
    Shared tD0;                                 // 0xd0
    Weak tE0;                                   // 0xe0
    Shared tF0;                                 // 0xf0

    Started_1414582A0 sub_00000001414582A0(void* p);   // 0x00000001414582A0
    __forceinline void Take(Started_1414582A0&& t)
    {
        tD0 = static_cast<Shared&&>(t.tObject);
        tE0 = static_cast<Weak&&>(t.tOwner);
    }
    Object_141457EF0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, const Shared& tOptionsIn, void* a9, const Shared& a10);
};

// Keeps what it is given and starts.
// 0x0000000141457EF0
Object_141457EF0::Object_141457EF0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, const Shared& tOptionsIn, void* a9, const Shared& a10)
    : pVtbl(g_0000000141730A30), p08(a1), p10(a2), tOptions(tOptionsIn), t28(tOptions.pObject), pA8(a7), pB0(a5), pB8(a6), pC0(a4), pC8(a3), tF0(a10)
{
    Log_141457EF0();
    Log_141457EF0();
    Log_141457EF0();
    Take(sub_00000001414582A0(a9));
}
