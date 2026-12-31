// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    __forceinline bool TryAddUse()
    {
        long n = nUses;
        while (n != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
template <class T>
struct Shared
{
    T* pObject;                                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Shared(const Shared& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddUse())
            pObject = nullptr;
    }
    __forceinline ~Shared()
    {
        if (pRep)
            pRep->Release();
    }
};
int sub_000000014144F570();   // 0x000000014144F570
struct Clock_14146B900;
struct Source_14146B900
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual Shared<Clock_14146B900> GetClock();
};
struct Options_14146B900;
struct Event_14146B900
{
    virtual ~Event_14146B900();

    char a08[0x50];

};
Event_14146B900* sub_000000014146B900(void* pWhere, const Shared<Source_14146B900>& tSource, long long nTime, const Options_14146B900& tOptions);   // 0x000000014146B900
template <class T>
struct Optional
{
    alignas(T) char aValue[sizeof(T)];          // 0x00
    bool bHas;                                  // 0x08

    __forceinline T& Value() { return reinterpret_cast<T&>(aValue); }
    __forceinline const T& Value() const { return reinterpret_cast<const T&>(aValue); }
    __forceinline Optional() : bHas(false) {}
    __forceinline Optional(const T& t) : bHas(true) { Value() = t; }
    __forceinline Optional(const Optional& t) : bHas(t.bHas)
    {
        if (bHas)
            new (aValue) T(t.Value());
    }
    __forceinline ~Optional() { bHas = false; }
};
extern const char g_0000000141732720[];   // 0x0000000141732720
// Puts what the samplers have into an event.
struct Visitor_1414533D0
{
    const void* pVtbl;                          // 0x00
    Optional<long long> tTime;                  // 0x08
    Optional<long long> tEnd;                   // 0x18
    Event_14146B900* pEvent;                    // 0x28
    Shared<Clock_14146B900> tClock;             // 0x30

    __forceinline Visitor_1414533D0(Event_14146B900* p, long long nTime, const Optional<long long>& t, const Shared<Clock_14146B900>& c)
        : pVtbl(g_0000000141732720), tTime(nTime), tEnd(t), pEvent(p), tClock(c) {}
};
struct Sampler_1414533D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Begin(long long nTime);
    virtual void Clear();
    virtual void Visit(Visitor_1414533D0& t);
};
struct Node_1414533D0
{
    Node_1414533D0* pNext;                      // 0x00
    char a08[0x80];
    Sampler_1414533D0* pSampler;                // 0x88
};
struct Iterator_1414533D0
{
    Node_1414533D0* pNode;
    Node_1414533D0** ppBucket;
    Node_1414533D0** ppEnd;

    __forceinline Iterator_1414533D0() : pNode(nullptr), ppBucket(nullptr), ppEnd(nullptr) {}
    __forceinline void Skip()
    {
        if (pNode <= (Node_1414533D0*)0)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
    __forceinline void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
};
struct Samplers_1414533D0
{
    unsigned long long nBuckets;                // 0x00
    Node_1414533D0** ppBuckets;                 // 0x08

    __forceinline Iterator_1414533D0 begin()
    {
        Iterator_1414533D0 t;
        if (ppBuckets)
        {
            t.pNode = *ppBuckets;
            t.ppBucket = ppBuckets;
            t.ppEnd = ppBuckets + nBuckets;
            t.Skip();
        }
        return t;
    }
};
struct Locked_141454AF0
{
    void* p00;                                  // 0x00
    char tOptions[0x40];                        // 0x08
    Shared<Source_14146B900> tSource;           // 0x48
    char a58[0x18];
    Samplers_1414533D0 tSamplers;               // 0x70
};
__forceinline void Log_1414533D0()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
__forceinline void Restart(Sampler_1414533D0* p, bool bAll, long long nTime)
{
    if (bAll)
        p->Clear();
    else
        p->Begin(nTime);
}
__forceinline Optional<long long> Since(bool bAll, long long nTime) { return bAll ? Optional<long long>() : Optional<long long>(nTime); }
struct EventPtr
{
    Event_14146B900* p;
    __forceinline explicit EventPtr(Event_14146B900* a) : p(a) {}
    __forceinline ~EventPtr() { delete p; }
};
__forceinline Event_14146B900* NewEvent(const Shared<Source_14146B900>& tSource, long long nTime, const Options_14146B900& tOptions)
{
    void* const pMemory = GetAllocator()->Allocate(0x58, 0x10);
    if (!pMemory)
        return nullptr;
    return sub_000000014146B900(pMemory, tSource, nTime, tOptions);
}
__forceinline void Send(Locked_141454AF0& tThis, bool bFlag, long long nTime)
{
    const EventPtr tEvent(NewEvent(tThis.tSource, nTime, reinterpret_cast<const Options_14146B900&>(tThis.tOptions)));
    const Shared<Clock_14146B900>& tClock = tThis.tSource.pObject->GetClock();
    Visitor_1414533D0 tVisitor(tEvent.p, nTime, Since(bFlag, nTime), tClock);
    for (Iterator_1414533D0 t = tThis.tSamplers.begin(); t.pNode; t.Next())
    {
        Sampler_1414533D0* const& p = t.pNode->pSampler;
        p->Visit(tVisitor);
        Restart(p, bFlag, nTime);
    }
}
// Sends what every sampler has, and starts them again; without a service it only starts them again.
// 0x00000001414533D0
void sub_00000001414533D0(Locked_141454AF0* pThis, bool bFlag, void* pState)
{
    const long long nTime = reinterpret_cast<long long>(pState);
    if (!pThis->tSource.pObject)
    {
        Log_1414533D0();
        for (Iterator_1414533D0 t = pThis->tSamplers.begin(); t.pNode; t.Next())
            Restart(t.pNode->pSampler, bFlag, nTime);
        return;
    }
    Log_1414533D0();
    const EventPtr tEvent(NewEvent(pThis->tSource, nTime, reinterpret_cast<const Options_14146B900&>(pThis->tOptions)));
    const Shared<Clock_14146B900>& tClock = pThis->tSource.pObject->GetClock();
    Visitor_1414533D0 tVisitor(tEvent.p, nTime, Since(bFlag, nTime), tClock);
    for (Iterator_1414533D0 t = pThis->tSamplers.begin(); t.pNode; t.Next())
    {
        Sampler_1414533D0* const& p = t.pNode->pSampler;
        p->Visit(tVisitor);
        Restart(p, bFlag, nTime);
    }

}
