// Looks up the service registered under a type key and, when it is ready, posts it a job holding the name and the callback: the
// name with the callback bound to it is wrapped in a blz::function, and that and the name are bound to the service.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007FF80(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeConditionVariable(_RTL_CONDITION_VARIABLE* pVariable);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

// The same interface of a callback that takes arguments: a type of its own in the source (one signature per type), which the
// linker folded with the one above.
struct CallbackImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual CallbackImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual CallbackImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14007FF80
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14007FF80(const Function_14007FF80& tOther) : nValue(1)
    {
        sub_000000014007FF80(&nValue, &tOther.nValue);
    }
    Function_14007FF80(Function_14007FF80&& tOther)
    {
        sub_00000001400660D0(&nValue, &tOther.nValue);
    }
    template <class Impl, class Callable>
    Function_14007FF80(Impl*, Callable tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14007FF80(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Function_14007FF80()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10  negative: pData isn't owned
    unsigned long long aBuffer[2];              // 0x18  0x10 characters

    String_1400357E0(const String_1400357E0& tOther);
    String_1400357E0(String_1400357E0&& tOther);   // 0x000000014005D040
    __forceinline ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, p);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
__forceinline String_1400357E0::String_1400357E0(const String_1400357E0& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nSize); }


struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_140BDA6E0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

// What the job calls: the callback, given the name.
struct Named_140BDA6E0
{
    const String_1400357E0 tName;                // 0x00  captured from a const reference, so it is copied, not moved
    Function_14007FF80 tCallback;                // 0x28

    __forceinline Named_140BDA6E0(const String_1400357E0& s, Function_14007FF80&& f) : tName(s), tCallback(static_cast<Function_14007FF80&&>(f)) {}
    __forceinline Named_140BDA6E0(Named_140BDA6E0&& t) : tName(t.tName), tCallback(static_cast<Function_14007FF80&&>(t.tCallback)) {}
    ~Named_140BDA6E0();   // 0x0000000140BC82C0
};

struct FunctionImpl_Named_140BDA6E0 : CallbackImplBase, Named_140BDA6E0
{
	FunctionImpl_Named_140BDA6E0(Named_140BDA6E0&& tCallable) : Named_140BDA6E0(static_cast<Named_140BDA6E0&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000140BC8E60
	void Invoke() override;   // 0x0000000140BDBA30
	void GetTypeInfo() override;   // 0x0000000140B95940
	CallbackImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140BDB970
	CallbackImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140BDB9D0
	void* GetCallable() override;   // 0x000000014005F0E0
};

struct Service_140BDA6E0;

struct Arguments_140BDA6E0
{
    const Function_14007FF80 tCallback;          // 0x00
    String_1400357E0 tName;                      // 0x28

    __forceinline Arguments_140BDA6E0(const String_1400357E0& s, const Function_14007FF80& f) : tCallback(f), tName(s) {}
    __forceinline Arguments_140BDA6E0(Arguments_140BDA6E0&& t) : tCallback(t.tCallback), tName(static_cast<String_1400357E0&&>(t.tName)) {}
    ~Arguments_140BDA6E0();   // 0x000000014108FE20
};

typedef void (*Handler_140BDA6E0)();
void sub_000000014108FE80();   // 0x000000014108FE80

struct Bound_140BDA6E0
{
    Handler_140BDA6E0 pfnHandler;                // 0x00
    Arguments_140BDA6E0 tArguments;              // 0x08
    Service_140BDA6E0* pService;                 // 0x58

    __forceinline Bound_140BDA6E0(Handler_140BDA6E0 pfn, Service_140BDA6E0* p, const String_1400357E0& s, const Function_14007FF80& f) : pfnHandler(pfn), tArguments(s, f), pService(p) {}
    __forceinline Bound_140BDA6E0(Bound_140BDA6E0&& t) : pfnHandler(t.pfnHandler), tArguments(static_cast<Arguments_140BDA6E0&&>(t.tArguments)), pService(t.pService) {}
};

struct FunctionImpl_Bound_140BDA6E0 : FunctionImplBase, Bound_140BDA6E0
{
	FunctionImpl_Bound_140BDA6E0(Bound_140BDA6E0&& tCallable) : Bound_140BDA6E0(static_cast<Bound_140BDA6E0&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000141099800
	void Invoke() override;   // 0x00000001410982E0
	void GetTypeInfo() override;   // 0x0000000140C8FC20
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141098250
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141098260
	void* GetCallable() override;   // 0x000000014005F0E0
};

struct Service_140BDA6E0
{
    void* pUnknown00;                            // 0x000
    JobQueue_140BDA6E0* pQueue;                  // 0x008
    char ab0010[0x2C8 - 0x10];
    bool bStarted;                               // 0x2C8
    bool bConnected;                             // 0x2C9
    bool bReady;                                 // 0x2CA

    __forceinline bool IsReady() const { return bStarted && bConnected && bReady; }
    __forceinline void Post(const String_1400357E0& tName, const Function_14007FF80& tCallback)
    {
        Function_14007FF80 tJob((FunctionImpl_Bound_140BDA6E0*)nullptr, Bound_140BDA6E0(sub_000000014108FE80, this, tName, tCallback));
        JobQueue_140BDA6E0* pJobs = pQueue;
        AcquireSRWLockExclusive(&pJobs->tLock);
        ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pJobs->tJobs)) Function_14007FF80(tJob);
        ReleaseSRWLockExclusive(&pJobs->tLock);
        WakeConditionVariable(&pJobs->tWake);
    }
};

struct Node_140BDA6E0
{
    Node_140BDA6E0* pNext;                       // 0x00
    unsigned long long nKey;                     // 0x08
    Service_140BDA6E0* pService;                 // 0x10
};

struct Registry_140BDA6E0
{
    char ab0000[0x38];
    unsigned long long nBucketCount;             // 0x38
    Node_140BDA6E0** ppBuckets;                  // 0x40

    // The key is always registered, so the chain is walked without a check for its end.
    __forceinline Service_140BDA6E0* Get(const unsigned long long& nKey)
    {
        unsigned long long nHash = nKey;
        nHash ^= nHash >> 33;
        nHash *= 0xff51afd7ed558ccdull;
        nHash ^= nHash >> 33;
        nHash *= 0xc4ceb9fe1a85ec53ull;
        nHash ^= nHash >> 33;
        Node_140BDA6E0* pNode = ppBuckets[nHash & (nBucketCount - 1)];
        while (pNode)
        {
            if (nKey == pNode->nKey)
                return pNode->pService;
            pNode = pNode->pNext;
        }
        __assume(0);
    }
};

extern unsigned long long g_00000001418AFBF8;   // 0x00000001418AFBF8

struct Client_140BDA6E0
{
    Registry_140BDA6E0* pRegistry;               // 0x00

    void sub_0000000140BDA6E0(const String_1400357E0& tName, Function_14007FF80&& tCallback);
};

// 0x0000000140BDA6E0
void Client_140BDA6E0::sub_0000000140BDA6E0(const String_1400357E0& tName, Function_14007FF80&& tCallback)
{
    if (!pRegistry)
        return;
    Service_140BDA6E0* pService = pRegistry->Get(g_00000001418AFBF8);
    if (!pService->IsReady())
        return;
    pService->Post(tName, Function_14007FF80((FunctionImpl_Named_140BDA6E0*)nullptr, Named_140BDA6E0(tName, static_cast<Function_14007FF80&&>(tCallback))));
}
