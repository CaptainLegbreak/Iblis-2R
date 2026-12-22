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

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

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
struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_141112610
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141112610;

void sub_0000000141112790(Owner_141112610* pOwner, const Function_14008F8C0& tCallback);   // 0x0000000141112790

// The callback as the job keeps it.
struct KeptCallback_141112610
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141112610(const Function_14008F8C0& tOther) : nValue(1) { sub_00000001400781C0((Storage_1400781C0*)&nValue, (Storage_1400781C0*)&tOther.nValue); }
    KeptCallback_141112610(const KeptCallback_141112610& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~KeptCallback_141112610() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// What the job calls its function with, kept as std::tuple keeps it: the owner in the class derived from the rest.
struct TupleCallback_141112610
{
    KeptCallback_141112610 tCallback;               // 0x00

    TupleCallback_141112610(const Function_14008F8C0& f) : tCallback(f) {}
    TupleCallback_141112610(TupleCallback_141112610&& t) : tCallback(static_cast<KeptCallback_141112610&&>(t.tCallback)) {}
};
struct TupleOwner_141112610 : TupleCallback_141112610
{
    Owner_141112610* pOwner;                        // 0x28

    TupleOwner_141112610(Owner_141112610* o, const Function_14008F8C0& f) : TupleCallback_141112610(f), pOwner(o) {}
    TupleOwner_141112610(TupleOwner_141112610&& t) : TupleCallback_141112610(static_cast<TupleCallback_141112610&&>(t)), pOwner(t.pOwner) {}
};
struct Bound_141112610
{
    decltype(&sub_0000000141112790) pfn;            // 0x00
    TupleOwner_141112610 tArguments;                // 0x08

    Bound_141112610(decltype(&sub_0000000141112790) p, Owner_141112610* o, const Function_14008F8C0& f) : pfn(p), tArguments(o, f) {}
    Bound_141112610(Bound_141112610&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_141112610&&>(t.tArguments)) {}
};

struct FunctionImpl_141112610 : FunctionImplBase, Bound_141112610
{
    FunctionImpl_141112610(Bound_141112610&& t) : Bound_141112610(static_cast<Bound_141112610&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141102DF0
    void Invoke() override;   // 0x000000014111D580
    void GetTypeInfo() override;   // 0x000000014008E3A0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014111D500
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014111D510
    void* GetCallable() override;   // 0x000000014005F300
};

struct Owner_141112610
{
    void* pUnknown00;                               // 0x00
    JobQueue_141112610* pQueue;                     // 0x08

    void sub_0000000141112610(const Function_14008F8C0& tCallback);
};

// Queues a call of 0x141112790 with a copy of the callback.
// 0x0000000141112610
void Owner_141112610::sub_0000000141112610(const Function_14008F8C0& tCallback)
{
    Function_14008F8C0 tJob((FunctionImpl_141112610*)nullptr, Bound_141112610(&sub_0000000141112790, this, tCallback));
    JobQueue_141112610* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
