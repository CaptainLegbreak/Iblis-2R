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
    Function_14007FF80(Impl*, Callable&& tCallable) : nValue(1)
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

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
#include <intrin.h>
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);
typedef long long (*sub_0000000141C2D860_Fn)();
extern sub_0000000141C2D860_Fn g_0000000141C2D860;   // 0x0000000141C2D860

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator_415AEB00* g_0000000141E3F510;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern void* g_0000000141631598[];   // 0x0000000141631598

class RefCount_00000001407D5F40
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
struct SharedBlock_1401390A0
{
    const void* pVtbl;                              // 0x00
    int nUses;                                      // 0x08
    int nWeaks;                                     // 0x0C
    union Storage
    {
        Storage() {}
        int nValue;
    } uStorage;                                     // 0x10

    SharedBlock_1401390A0() : nUses(1), nWeaks(1)
    {
        pVtbl = g_0000000141631598;
        memset(&uStorage, 0, sizeof(uStorage));
    }
};

static __forceinline void ConstructBlock(void* p) { ::new (p) SharedBlock_1401390A0(); _ReadWriteBarrier(); }
struct SharedNumber_1401390A0
{
    int* pValue;                                    // 0x00
    RefCount_00000001407D5F40* pCount;              // 0x08

    SharedNumber_1401390A0(SharedBlock_1401390A0* pBlock) : pValue(&pBlock->uStorage.nValue) { pCount = (RefCount_00000001407D5F40*)pBlock; _ReadWriteBarrier(); }
    __forceinline SharedNumber_1401390A0(const SharedNumber_1401390A0& t) : pValue(t.pValue), pCount(t.pCount)
    {
        if (pCount && !pCount->AddUse())
            pValue = nullptr;
    }
    __forceinline SharedNumber_1401390A0(SharedNumber_1401390A0&& t) : pValue(t.pValue), pCount(t.pCount)
    {
        t.pValue = nullptr;
        t.pCount = nullptr;
    }
    __forceinline ~SharedNumber_1401390A0()
    {
        if (pCount)
            pCount->Release();
    }
    static __forceinline SharedNumber_1401390A0 Make()
    {
        IAllocator_415AEB00* pAllocator = g_0000000141E3F510;
        if (!pAllocator)
        {
            g_0000000141E3F448.pVtbl = g_000000014169B820;
            pAllocator = (IAllocator_415AEB00*)&g_0000000141E3F448;
            g_0000000141E3F510 = pAllocator;
        }
        SharedBlock_1401390A0* p = (SharedBlock_1401390A0*)((void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1])(pAllocator, sizeof(SharedBlock_1401390A0), 16);
        SharedBlock_1401390A0* q = __builtin_launder(p);
        if (q)
            ::new (p) SharedBlock_1401390A0();
        _ReadWriteBarrier();
        return SharedNumber_1401390A0(q);
    }
};

inline unsigned long long NowInNanoseconds()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141C2D860());
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

struct ScopedLock_1401390A0
{
    _RTL_SRWLOCK* pLock;

    __forceinline ScopedLock_1401390A0(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~ScopedLock_1401390A0() { ReleaseSRWLockExclusive(pLock); }
};
extern _RTL_SRWLOCK g_0000000141D23638;   // 0x0000000141D23638

struct Object_140138CB0
{
    bool b00;                                       // 0x00
    void* tJobs[4];                                 // 0x08
};
Object_140138CB0* sub_0000000140138CB0();   // 0x0000000140138CB0

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

// The callback as the job keeps it.
struct KeptCallback_1401390A0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1401390A0(const Function_14007FF80& tOther) : nValue(1) { sub_000000014006E5A0((Storage_14006E5A0*)&nValue, (Storage_14006E5A0*)&tOther.nValue); }
    KeptCallback_1401390A0(const KeptCallback_1401390A0& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~KeptCallback_1401390A0() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: the callback, when it is due and the shared number.
struct Handler_140139350
{
    KeptCallback_1401390A0 tCallback;   // 0x00
    unsigned long long nTime;   // 0x28
    SharedNumber_1401390A0 tState;   // 0x30

    Handler_140139350(const Function_14007FF80& tCallback_, unsigned long long nTime_, const SharedNumber_1401390A0& tState_)
        : tCallback(tCallback_), nTime(nTime_), tState(tState_) {}
    Handler_140139350(Handler_140139350&& t)
        : tCallback(static_cast<KeptCallback_1401390A0&&>(t.tCallback)), nTime(t.nTime), tState(static_cast<SharedNumber_1401390A0&&>(t.tState)) {}
    ~Handler_140139350();   // 0x0000000140139350
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_1401390A0 : FunctionImplBase, Handler_140139350
{
    FunctionImpl_1401390A0(Handler_140139350&& t) : Handler_140139350(static_cast<Handler_140139350&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401419C0
    void Invoke() override;   // 0x0000000140141750
    void GetTypeInfo() override;   // 0x0000000140141730
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140141680
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140141690
    void* GetCallable() override;   // 0x000000014005F0E0
};

// Queues a job that calls the callback 40 ms from now, with a number the calls share.
// 0x00000001401390A0
void sub_00000001401390A0(Function_14007FF80 tCallback)
{
    ScopedLock_1401390A0 tLock(&g_0000000141D23638);
    Object_140138CB0* pQueue = sub_0000000140138CB0();
    const unsigned long long nTime = NowInNanoseconds() + 40000000;
    SharedNumber_1401390A0 tState = SharedNumber_1401390A0::Make();
    Function_14007FF80 tJob((FunctionImpl_1401390A0*)nullptr, Handler_140139350(tCallback, nTime, tState));
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
}
