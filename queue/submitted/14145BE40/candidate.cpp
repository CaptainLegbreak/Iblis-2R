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
IAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator, seen through the interface this unit names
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
__forceinline void Exchange(T& a, T& b)
{
    T const t = a;
    a = b;
    b = t;
}
template <class T>
struct Shared
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    __forceinline Shared() : pObject(nullptr), pRep(nullptr) {}
    __forceinline Shared(Shared&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    __forceinline void Swap(Shared& t)
    {
        Exchange(pObject, t.pObject);
        Exchange(pRep, t.pRep);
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
        IRefCount* const pCount = pRep;
        if (pCount)
            pCount->Release();
    }
};
struct Message_0000000141489AA0
{
    const void* pVtbl;                      // 0x00
    char a08[0xA0];                         // 0x08

    Message_0000000141489AA0(const Message_0000000141489AA0& t);
    ~Message_0000000141489AA0();   // 0x0000000141488200
};
Shared<Message_0000000141489AA0> sub_00000001414512D0(const Message_0000000141489AA0& tFrom);   // 0x00000001414512D0
Message_0000000141489AA0 sub_0000000141461D00();   // 0x0000000141461D00
// iblis: differs it returns the message in the memory of the caller, which the definition names as its argument
int sub_000000014144F570();   // 0x000000014144F570

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct RepeatedPtr_1414752C0
{
    void* pArena;                           // 0x00
    int nCurrent;                           // 0x08
    int nTotal;                             // 0x0c
    void* pRep;                             // 0x10

    __forceinline ~RepeatedPtr_1414752C0() { sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(this)); }
};
struct String_1414752C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;       // the top bit: the characters are in the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline ~String_1414752C0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator* const pAllocator = sub_0000000140B3AC60();
            pAllocator->Free(pAllocation);
        }
    }
};
extern const char g_0000000141734000[];   // 0x0000000141734000
struct IStats_1414752C0;
// A session's summary.
struct Summary_1414752C0
{
    const void* pVtbl;                      // 0x00
    String_1414752C0 tName;                 // 0x08
    int nHas;                               // 0x30
    RepeatedPtr_1414752C0 tA;               // 0x38
    void* p50;                              // 0x50
    RepeatedPtr_1414752C0 tB;               // 0x58
    int nUptime;                            // 0x70

    Summary_1414752C0(void* pEnvironment, IStats_1414752C0* pStats, long long nNow);   // 0x00000001414752C0
    __forceinline ~Summary_1414752C0() { pVtbl = g_0000000141734000; }
};
struct Time_14145BE40
{
    long long nValue;                       // 0x00: nanoseconds
    Time_14145BE40(const Time_14145BE40& t);
    __forceinline long long Milliseconds() const { return nValue / 1000000; }
};
struct IClock_14145BE40
{
    virtual void Slot0();
    virtual Time_14145BE40 Now();
};
struct Context_14145BE40
{
    int nKind;                              // 0x00
    Shared<Message_0000000141489AA0> tMessage;   // 0x08

    __forceinline Context_14145BE40() : nKind(0) {}
};
struct ISink_14145BE40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Send(const Summary_1414752C0& tSummary, const Context_14145BE40& tContext);
};
struct Session_14145BE40
{
    char a00[8];
    void** ppEnvironment;                   // 0x08
    IStats_1414752C0* pStats;               // 0x10
    ISink_14145BE40* pSink;                 // 0x18
    IClock_14145BE40* pClock;               // 0x20
    bool bSent;                             // 0x28

    void sub_000000014145BE40();
};

// Sends the session's summary once.
// 0x000000014145BE40
void Session_14145BE40::sub_000000014145BE40()
{
    if (bSent)
        return;
    if (sub_000000014144F570())
        sub_000000014144F570();
    const Summary_1414752C0 tSummary(*ppEnvironment, pStats, pClock->Now().Milliseconds());
    Context_14145BE40 tContext;
    tContext.tMessage = sub_00000001414512D0(sub_0000000141461D00());
    pSink->Send(tSummary, tContext);
    bSent = true;
}
