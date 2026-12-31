// iblis: std:c++17
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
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
        const long n = _InterlockedExchangeAdd(pn, -1);
        if (n - 1 == 0)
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
extern const char g_00000001417339E8[];   // 0x00000001417339E8
struct Message_0000000141489AA0
{
    void MergeFrom(const Message_0000000141489AA0& from);   // 0x0000000141489AA0
};
struct sub_0000000141488190_Msg;
void sub_0000000141488190(sub_0000000141488190_Msg* m);   // 0x0000000141488190
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000full; *pData = 0; }
    __forceinline String_1400357E0(const String_1400357E0& t) : String_1400357E0(t.pData, t.nSize) {}
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    __forceinline ~String_1400357E0()
    {
        if ((long long)nCapacity >= 0)
        {
            char* const p = pData;
            reinterpret_cast<IAllocator*>(sub_0000000140B3AC60())->Free(p);
        }
    }
};
// What describes the program that sends.
struct Context_141489AA0
{
    const void* pVtbl;                          // 0x00
    String_1400357E0 tUnknownFields;            // 0x08
    char a30[0x78];                             // 0x30

    __forceinline Context_141489AA0(const Context_141489AA0& from) : pVtbl(g_00000001417339E8)
    {
        sub_0000000141488190(reinterpret_cast<sub_0000000141488190_Msg*>(this));
        reinterpret_cast<Message_0000000141489AA0*>(this)->MergeFrom(reinterpret_cast<const Message_0000000141489AA0&>(from));
    }
};
struct Counts   // vtable 0x0000000141645AF8
{
    virtual void* Destroy(unsigned int nFlags);              // 0x000000014006E660
    virtual void* void_vtable();                             // 0x0000000140078600
    virtual void Slot2();                                    // 0x00000001400785F0
    virtual void DeleteThis();                               // 0x00000001400785D0
    long nUses;                                 // 0x08
    long nWeaks;                                // 0x0c

    __forceinline Counts() : nUses(1), nWeaks(1) {}

};
// The make_shared control block: counts, then the object in place.
template <class T> struct Block : Counts
{
    T tObject;                                  // 0x10

    template <class... A> __forceinline Block(const A&... a) : Counts(), tObject(a...) {}
};
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct RefCount
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
template <class T> struct Shared
{
    T* pObject;                                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Shared() : pObject(nullptr), pRep(nullptr) {}
    __forceinline explicit Shared(Block<T>* p) : pObject(&p->tObject), pRep(reinterpret_cast<IRefCount*>(p)) {}
    __forceinline Shared(const Shared& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !reinterpret_cast<RefCount*>(pRep)->IncrementIfNonZero())
            pObject = nullptr;
    }
    __forceinline ~Shared()
    {
        if (pRep)
            pRep->Release();
    }
    __forceinline void Reset(Block<T>* p)
    {
        pObject = &p->tObject;
        pRep = reinterpret_cast<IRefCount*>(p);
    }
};
template <class T, class... A> __forceinline Block<T>* NewBlock(const A&... a)
{
    return new (GetAllocator()->Allocate(sizeof(Block<T>), 0x10)) Block<T>(a...);
}
// What a client asks for: a level and the program's description.
struct Options_141470130
{
    int nLevel;                                 // 0x00
    const Context_141489AA0* pContext;          // 0x08
};
extern const char g_0000000141732748[];   // 0x0000000141732748
extern const char g_0000000141732730[];   // 0x0000000141732730
// Copied in: the verified body of 0x000000014146F5C0. The original's link step knew what it does with its arguments.
namespace
{

template<class T> struct Shared_14146F5C0
{
    T* pObject;                             // 0x00
    RefCount* pCount;             // 0x08

    Shared_14146F5C0(const Shared_14146F5C0& t) : pObject(t.pObject), pCount(t.pCount)
    {
        if (pCount && !pCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
struct Limits_14146F5C0
{
    char unk0x00[0x30];
    unsigned int nHas;                      // 0x30

    char unk0x34[0xC];
    unsigned long long nFirst;              // 0x40
    unsigned long long nSecond;             // 0x48
};
struct Optional_14146F5C0
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08

    Optional_14146F5C0() { bHasValue = false; }
    Optional_14146F5C0& operator=(unsigned long long n)
    {
        nValue = n;
        if (!bHasValue)
            bHasValue = true;
        return *this;
    }
};
// A number in a class of its own, a time perhaps.
struct Value_14146F5C0 { unsigned long long n; __forceinline Value_14146F5C0(const unsigned long long& t) : n(t) {} };
// Two pointers that start empty, a shared pointer perhaps.
struct Empty_14146F5C0 { void* p; void* q; __forceinline Empty_14146F5C0() { p = nullptr; q = nullptr; } };
struct Client_14146F5C0
{
    const void* pVtbl;                      // 0x00
    const void* pVtbl2;                     // 0x08
    Shared_14146F5C0<void> tOwner;          // 0x10
    Shared<Context_141489AA0> tLimits;   // 0x20
    String_1400357E0 tFirst;                // 0x30
    String_1400357E0 tSecond;               // 0x58
    String_1400357E0 tThird;                // 0x80
    int nKind;                              // 0xA8
    Value_14146F5C0 nB0;                 // 0xB0
    Optional_14146F5C0 tMinimum;            // 0xB8
    Optional_14146F5C0 tMaximum;            // 0xC8
    Empty_14146F5C0 tD8;                              // 0xD8
    int nE8;                                // 0xE8
    Empty_14146F5C0 tF0;                              // 0xF0

    __declspec(noinline) Client_14146F5C0(const Shared_14146F5C0<void>& tOwner_, String_1400357E0 tFirst_, String_1400357E0 tSecond_, String_1400357E0 tThird_, int nKind_, const Shared<Context_141489AA0>& tLimits_, const unsigned long long& n);
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_14146F5C0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

__forceinline bool Bit(unsigned int nBits, int n) { return (nBits >> n) & 1; }
// Makes a client: its source, the program's description, three texts and the limits that the description sets.
// 0x000000014146F5C0
Client_14146F5C0::Client_14146F5C0(const Shared_14146F5C0<void>& tOwner_, String_1400357E0 tFirst_, String_1400357E0 tSecond_, String_1400357E0 tThird_, int nKind_, const Shared<Context_141489AA0>& tLimits_, const unsigned long long& n)
    : pVtbl(g_0000000141732748), pVtbl2(g_0000000141732730), tOwner(tOwner_), tLimits(tLimits_), tFirst(tFirst_), tSecond(tSecond_), tThird(tThird_), nKind(nKind_), nB0(n), tD8(), nE8(0), tF0()
{
    DroppedBuffer_14146F5C0(3);
    const Limits_14146F5C0* const p = reinterpret_cast<const Limits_14146F5C0*>(tLimits.pObject);
    if (p)
    {
        unsigned int nBits = p->nHas;
        if (Bit(nBits, 1))
        {
            tMinimum = p->nFirst;
            nBits = p->nHas;
        }
        if (Bit(nBits, 2))
            tMaximum = p->nSecond;
    }
}
}
__forceinline Block<Client_14146F5C0>* NewClient(const Shared_14146F5C0<void>& tSource, const String_1400357E0& a, const String_1400357E0& b, const String_1400357E0& c, int nLevel, const Shared<Context_141489AA0>& tContext, const unsigned long long& tTime)
{
    return NewBlock<Client_14146F5C0>(tSource, a, b, c, nLevel, tContext, tTime);
}
// Makes a client with its own copy of the program's description.
// Its fourth argument is never read, so what it is isn't known.
// 0x0000000141470130
Shared<Client_14146F5C0> sub_0000000141470130(const String_1400357E0& a, const String_1400357E0& b, const String_1400357E0& c, const void* pUnused, const Options_141470130* pOptions, const Shared_14146F5C0<void>& tSource, const unsigned long long& tTime)
{
    Shared<Context_141489AA0> tContext;
    if (pOptions && pOptions->pContext)
        tContext.Reset(NewBlock<Context_141489AA0>(*pOptions->pContext));
    const int nLevel = pOptions ? pOptions->nLevel : 0;
    return Shared<Client_14146F5C0>(NewClient(tSource, a, b, c, nLevel, tContext, tTime));
}
