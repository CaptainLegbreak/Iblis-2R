// iblis: std:c++17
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* AllocPayload_14008F8C0(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14008F8C0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14008F8C0(const Function_14008F8C0& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
    }
    Function_14008F8C0(Function_14008F8C0&& tOther)
    {
        sub_000000014006B8F0(&nValue, &tOther.nValue);
    }
    template <class Impl, class Callable>
    Function_14008F8C0(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14008F8C0(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Function_14008F8C0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
#include <intrin.h>
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);
typedef long long (*sub_0000000141D1CA38_Fn)();
extern sub_0000000141D1CA38_Fn g_0000000141D1CA38;   // 0x0000000141D1CA38

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator_415AEB00* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern void* g_000000014171D658[];   // 0x000000014171D658

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                            // 0x08
    long volatile nWeaks;                           // 0x0C

    bool AddUse()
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
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nWeaks_ = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nWeaks_ - 1 == 0)
                DeleteThis();
        }
    }
};

inline void* operator new(size_t nSize, IAllocator_415AEB00* pAllocator, size_t nAlign) noexcept
{
    return ((void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1])(pAllocator, nSize, nAlign);
}

// A shared number and its counts in one block.
struct SharedBlock_140167580
{
    const void* pVtbl;                              // 0x00
    int nUses;                                      // 0x08
    int nWeaks;                                     // 0x0C
    union Storage
    {
        Storage() {}
        int nValue;
    } uStorage;                                     // 0x10

    SharedBlock_140167580() : nUses(1), nWeaks(1)
    {
        pVtbl = g_000000014171D658;
        memset(&uStorage, 0, sizeof(uStorage));
    }
};

static __forceinline void ConstructBlock(void* p) { ::new (p) SharedBlock_140167580(); _ReadWriteBarrier(); }
struct SharedNumber_140167580
{
    int* pValue;                                    // 0x00
    RefCount_0000000140847080* pCount;              // 0x08

    SharedNumber_140167580(SharedBlock_140167580* pBlock) : pValue(&pBlock->uStorage.nValue) { pCount = (RefCount_0000000140847080*)pBlock; _ReadWriteBarrier(); }
    __forceinline SharedNumber_140167580(const SharedNumber_140167580& t) : pValue(t.pValue), pCount(t.pCount)
    {
        if (pCount && !pCount->AddUse())
            pValue = nullptr;
    }
    __forceinline SharedNumber_140167580(SharedNumber_140167580&& t) : pValue(t.pValue), pCount(t.pCount)
    {
        t.pValue = nullptr;
        t.pCount = nullptr;
    }
    __forceinline ~SharedNumber_140167580()
    {
        if (pCount)
            pCount->Release();
    }
    static __forceinline SharedNumber_140167580 Make()
    {
        IAllocator_415AEB00* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator_415AEB00*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        SharedBlock_140167580* p = (SharedBlock_140167580*)((void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1])(pAllocator, sizeof(SharedBlock_140167580), 16);
        SharedBlock_140167580* q = __builtin_launder(p);
        if (q)
            ::new (p) SharedBlock_140167580();
        _ReadWriteBarrier();
        return SharedNumber_140167580(q);
    }
};

inline unsigned long long NowInNanoseconds()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141D1CA38());
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

struct ScopedLock_140167580
{
    _RTL_SRWLOCK* pLock;

    __forceinline ScopedLock_140167580(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~ScopedLock_140167580() { ReleaseSRWLockExclusive(pLock); }
};
extern _RTL_SRWLOCK g_0000000141E128B8;   // 0x0000000141E128B8

struct Object_140167190
{
    bool b00;                                       // 0x00
    void* tJobs[4];                                 // 0x08
};
Object_140167190* sub_0000000140167190();   // 0x0000000140167190

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

// The callback as the job keeps it.
struct KeptCallback_140167580
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140167580(const Function_14008F8C0& tOther) : nValue(1) { sub_00000001400781C0((Storage_1400781C0*)&nValue, (Storage_1400781C0*)&tOther.nValue); }
    KeptCallback_140167580(const KeptCallback_140167580& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~KeptCallback_140167580() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// What the job keeps: the callback, when it is due and the shared number.
struct Handler_140167830
{
    KeptCallback_140167580 tCallback;   // 0x00
    unsigned long long nTime;   // 0x28
    SharedNumber_140167580 tState;   // 0x30

    Handler_140167830(const Function_14008F8C0& tCallback_, unsigned long long nTime_, const SharedNumber_140167580& tState_)
        : tCallback(tCallback_), nTime(nTime_), tState(tState_) {}
    Handler_140167830(Handler_140167830&& t)
        : tCallback(static_cast<KeptCallback_140167580&&>(t.tCallback)), nTime(t.nTime), tState(static_cast<SharedNumber_140167580&&>(t.tState)) {}
    ~Handler_140167830();   // 0x0000000140167830
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140167580 : FunctionImplBase, Handler_140167830
{
    FunctionImpl_140167580(Handler_140167830&& t) : Handler_140167830(static_cast<Handler_140167830&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014016FF00
    void Invoke() override;   // 0x000000014016FC90
    void GetTypeInfo() override;   // 0x000000014016FC70
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014016FBC0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014016FBD0
    void* GetCallable() override;   // 0x000000014005F300
};

// Queues a job that calls the callback 40 ms from now, with a number the calls share.
// 0x0000000140167580
void sub_0000000140167580(Function_14008F8C0 tCallback)
{
    ScopedLock_140167580 tLock(&g_0000000141E128B8);
    Object_140167190* pQueue = sub_0000000140167190();
    const unsigned long long nTime = NowInNanoseconds() + 40000000;
    SharedNumber_140167580 tState = SharedNumber_140167580::Make();
    Function_14008F8C0 tJob((FunctionImpl_140167580*)nullptr, Handler_140167830(tCallback, nTime, tState));
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
}
