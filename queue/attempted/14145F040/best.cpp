// iblis: std:c++17
struct _RTL_SRWLOCK_STUB { void* p; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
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
static IAllocator* g_pAllocator;   // 0x0000000141E3F510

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
int sub_000000014144F570();   // 0x000000014144F570
__forceinline void Trace()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
struct sub_0000000140B4CD70_Callback;
using sub_0000000140B4CD70_Function = void (*)(void*, sub_0000000140B4CD70_Callback*);
struct sub_0000000140B4CD70_Callback { void* pUnk0x00; sub_0000000140B4CD70_Function pfnCall; void* pContext; };
int sub_0000000140B4CD90(sub_0000000140B4CD70_Callback* p, sub_0000000140B4CD70_Function fn, void* context, unsigned stackSize);   // 0x0000000140B4CD90
struct Thread_140750830;
unsigned int sub_0000000140750830(Thread_140750830* pThread);   // 0x0000000140750830
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_0000000141732DE8[];   // 0x0000000141732DE8
extern const char g_000000014170B148[];   // 0x000000014170B148
extern const char g_00000001416A1A78[];   // 0x00000001416A1A78
struct Counts_14145F040
{
    const void* pVtbl;                          // 0x00
    long nUses;                                 // 0x08
    long nWeaks;                                // 0x0c

    __forceinline Counts_14145F040() : nUses(1), nWeaks(1) {}
};
template <class T>
struct Shared
{
    T* pObject;                                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Shared() : pObject(nullptr), pRep(nullptr) {}
    __forceinline Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    __forceinline Shared(Shared&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    __forceinline Shared& operator=(Shared&& t)
    {
        IRefCount* const pOld = pRep;
        pObject = t.pObject;
        pRep = t.pRep;
        t.pObject = nullptr;
        t.pRep = nullptr;
        if (pOld)
            pOld->Release();
        return *this;
    }
    __forceinline ~Shared()
    {
        if (pRep)
            pRep->Release();
    }
};
// What a new thread is given: its name, how much stack, which processors and which priority.
extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long n);
#pragma intrinsic(memcpy)
extern "C" void* memset(void* pTo, int c, unsigned long long n);
#pragma intrinsic(memset)
template <unsigned long long N> __forceinline void Copy(char (&aTo)[N], const char* sz)
{
    unsigned long long i = 0;
    for (; i < N - 1 && sz[i]; ++i)
        aTo[i] = sz[i];
    aTo[i] = 0;
}
__forceinline void Copy(char* pTo, unsigned long long nSize, const char* sz)
{
    while (--nSize && *sz)
        *pTo++ = *sz++;
    *pTo = 0;
}
struct ThreadParams_14145F040
{
    char szName[0x20];                          // 0x00
    unsigned int nStack;                        // 0x20
    unsigned int nAffinity;                     // 0x24
    int nPriority;                              // 0x28

};
struct __single_inheritance Worker_141475E20;
__forceinline void SetName(ThreadParams_14145F040& t, const char* sz) { Copy(t.szName, sz); }
struct Entry_14145F040
{
    void (Worker_141475E20::*pfnRun)();         // 0x00
    Worker_141475E20* pWorker;                  // 0x08
};
struct RunnerBase_14145F040
{
    const void* pVtbl;                          // 0x00
    ThreadParams_14145F040 tParams;             // 0x08

    __forceinline explicit RunnerBase_14145F040(const ThreadParams_14145F040& t) : tParams(t) {}
};
struct Runner_14145F040 : RunnerBase_14145F040
{
    Entry_14145F040 tEntry;                     // 0x38

    __forceinline Runner_14145F040(const ThreadParams_14145F040& t, void (Worker_141475E20::*pfn)(), Worker_141475E20* p) : RunnerBase_14145F040(t)
    {
        pVtbl = g_00000001416A1A78;
        const Entry_14145F040 tNew = { pfn, p };
        tEntry = tNew;
    }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
struct Thread_14145F040 : sub_0000000140B4CD70_Callback
{
    __forceinline Thread_14145F040(void (Worker_141475E20::*pfn)(), Worker_141475E20* p)
    {
        pUnk0x00 = nullptr;
        pfnCall = nullptr;
        pContext = nullptr;
        ThreadParams_14145F040 tParams;
        tParams.nStack = 0x100000;
        tParams.nAffinity = 0;
        char* const pName = tParams.szName;
        *pName = 0;
        tParams.nPriority = 4;
        Start(new Runner_14145F040(tParams, pfn, p));
    }
    __forceinline void Start(Runner_14145F040* p) { sub_0000000140B4CD90(this, reinterpret_cast<sub_0000000140B4CD70_Function>(sub_0000000140750830), p, p->tParams.nStack); }
};
struct ThreadBlock_14145F040 : Counts_14145F040
{
    Thread_14145F040 tObject;                   // 0x10

    __forceinline ThreadBlock_14145F040(void (Worker_141475E20::*pfn)(), Worker_141475E20* p) : tObject((pVtbl = g_000000014170B148, pfn), p) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
__forceinline Shared<Thread_14145F040> MakeThread(void (Worker_141475E20::*pfn)(), Worker_141475E20* p)
{
    ThreadBlock_14145F040* const pBlock = new ThreadBlock_14145F040(pfn, p);
    return Shared<Thread_14145F040>(&pBlock->tObject, reinterpret_cast<IRefCount*>(pBlock));
}
// A callable that is empty while its first word is 1.
struct Function_14145F040
{
    unsigned long long aWords[5];

    __forceinline Function_14145F040(const Function_14145F040& t)
    {
        aWords[0] = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Function_14145F040*>(&t)));
    }
};
struct Config_14145F040
{
    char a000[0xc4];
    unsigned int nSendInterval;                 // 0x0c4: in microseconds or hundredths of a millisecond, the image divides it by 100
    char a0c8[0x90];
    unsigned long long nSleep;                  // 0x158
    char a160[8];
    unsigned long long nAffinity;               // 0x168
    Function_14145F040 tOnStart;                // 0x170
    Function_14145F040 tOnStop;                 // 0x198
    int nPriority;                              // 0x1c0
};
struct Guard
{
    _RTL_SRWLOCK_STUB* pLock;

    __forceinline explicit Guard(_RTL_SRWLOCK_STUB& t) : pLock(&t) { AcquireSRWLockExclusive(&t); }
    __forceinline ~Guard() { ReleaseSRWLockExclusive(pLock); }
};
struct State_141475E20;
struct ISender_141475E20;
struct Service_14145F040;
__forceinline unsigned int Max(unsigned int a, unsigned int b) { return b <= a ? a : b; }
__forceinline const unsigned int& MaxR(const unsigned int& a, const unsigned int& b) { return a < b ? b : a; }
__forceinline long long Milliseconds(long long n) { return n * 1000000; }
struct Milliseconds_
{
    unsigned long long n;
    __forceinline explicit Milliseconds_(unsigned int nValue) : n(nValue) {}
    __forceinline Milliseconds_ AtLeast(unsigned int nMin) const { return n < nMin ? Milliseconds_(nMin) : *this; }
};
struct Duration_14145F040
{
    long long n;
    __forceinline Duration_14145F040() {}
    __forceinline explicit Duration_14145F040(long long nValue) : n(nValue) {}
    __forceinline Duration_14145F040(const Milliseconds_& t) : n(static_cast<long long>(t.n) * 1000000) {}
};
__forceinline Duration_14145F040 Convert(const Milliseconds_& t) { return Duration_14145F040(static_cast<long long>(t.n) * 1000000); }
__forceinline Duration_14145F040 FromMs(unsigned int n) { return Duration_14145F040(static_cast<long long>(n) * 1000000); }
__forceinline Duration_14145F040 FromHundreds(unsigned int n) { return FromMs(Max(n / 100, 50)); }
__forceinline Duration_14145F040 FromConfig(const Config_14145F040& t) { return FromMs(Max(t.nSendInterval / 100, 50)); }
struct Worker_141475E20
{
    const void* pVtbl;                          // 0x00
    Service_14145F040* pQueue;                  // 0x08
    State_141475E20* pState;                    // 0x10
    ISender_141475E20* pSender;                 // 0x18
    Shared<Thread_14145F040> tThread;           // 0x20
    _RTL_SRWLOCK_STUB tLock;                    // 0x30
    bool bRepeat;                               // 0x38
    unsigned long long nAffinity;               // 0x40
    int nPriority;                              // 0x48
    unsigned long long nInterval;               // 0x50
    Duration_14145F040 tToken;                  // 0x58
    Function_14145F040 tOnStart;                // 0x60
    Function_14145F040 tOnStop;                 // 0x88

    __forceinline Worker_141475E20(Service_14145F040* pTheQueue, State_141475E20* pTheState, ISender_141475E20* pTheSender, const Shared<Config_14145F040>& tConfig)
        : pVtbl(g_0000000141732DE8), pQueue(pTheQueue), pState(pTheState), pSender(pTheSender), bRepeat((InitializeSRWLock(&tLock), false))
        , nAffinity(tConfig.pObject->nAffinity), nPriority(tConfig.pObject->nPriority), nInterval(tConfig.pObject->nSleep)
        , tToken(FromMs(Max(tConfig.pObject->nSendInterval / 100, 50))), tOnStart(tConfig.pObject->tOnStart), tOnStop(tConfig.pObject->tOnStop) {}
    __forceinline void Start()
    {
        const Guard tGuard(tLock);
        if (!tThread.pObject)
        {
            bRepeat = true;
            tThread = MakeThread(&Worker_141475E20::sub_0000000141475E20, this);
        }
    }
    void sub_0000000141475E20();   // 0x0000000141475E20
};
struct WorkerBlock_14145F040 : Counts_14145F040
{
    Worker_141475E20 tObject;                   // 0x10

    __forceinline WorkerBlock_14145F040(Service_14145F040* pQueue, State_141475E20* pState, ISender_141475E20* pSender, const Shared<Config_14145F040>& tConfig)
        : tObject((pVtbl = g_0000000141645AF8, pQueue), pState, pSender, tConfig) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
__forceinline Shared<Worker_141475E20> MakeWorker(Service_14145F040* pQueue, State_141475E20* pState, ISender_141475E20* pSender, const Shared<Config_14145F040>& tConfig)
{
    WorkerBlock_14145F040* const pBlock = new WorkerBlock_14145F040(pQueue, pState, pSender, tConfig);
    return Shared<Worker_141475E20>(&pBlock->tObject, reinterpret_cast<IRefCount*>(pBlock));
}
struct Service_14145F040
{
    char a000[0x18];
    Shared<Config_14145F040> tConfig;           // 0x018
    char a028[0x88];
    Shared<ISender_141475E20> tSender;          // 0x0b0
    char a0c0[0x10];
    Shared<State_141475E20> tState;             // 0x0d0
    char a0e0[0x50];
    Shared<Worker_141475E20> tWorker;           // 0x130

    void sub_000000014145F040();
};
// Makes the worker that hands the service's messages over, and starts its thread.
// 0x000000014145F040
void Service_14145F040::sub_000000014145F040()
{
    Trace();
    tWorker = MakeWorker(this, tState.pObject, tSender.pObject, tConfig);
    tWorker.pObject->Start();
}
