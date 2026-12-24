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

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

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
struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_14108E230
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_14108E230;

void sub_000000014108E3B0(Owner_14108E230* pOwner, const Function_14007FF80& tCallback);   // 0x000000014108E3B0

// The callback as the job keeps it.
struct KeptCallback_14108E230
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_14108E230(const Function_14007FF80& tOther) : nValue(1) { sub_000000014006E5A0((Storage_14006E5A0*)&nValue, (Storage_14006E5A0*)&tOther.nValue); }
    KeptCallback_14108E230(const KeptCallback_14108E230& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~KeptCallback_14108E230() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job calls its function with, kept as std::tuple keeps it: the owner in the class derived from the rest.
struct TupleCallback_14108E230
{
    KeptCallback_14108E230 tCallback;               // 0x00

    TupleCallback_14108E230(const Function_14007FF80& f) : tCallback(f) {}
    TupleCallback_14108E230(TupleCallback_14108E230&& t) : tCallback(static_cast<KeptCallback_14108E230&&>(t.tCallback)) {}
};
struct TupleOwner_14108E230 : TupleCallback_14108E230
{
    Owner_14108E230* pOwner;                        // 0x28

    TupleOwner_14108E230(Owner_14108E230* o, const Function_14007FF80& f) : TupleCallback_14108E230(f), pOwner(o) {}
    TupleOwner_14108E230(TupleOwner_14108E230&& t) : TupleCallback_14108E230(static_cast<TupleCallback_14108E230&&>(t)), pOwner(t.pOwner) {}
};
struct Bound_14108E230
{
    decltype(&sub_000000014108E3B0) pfn;            // 0x00
    TupleOwner_14108E230 tArguments;                // 0x08

    Bound_14108E230(decltype(&sub_000000014108E3B0) p, Owner_14108E230* o, const Function_14007FF80& f) : pfn(p), tArguments(o, f) {}
    Bound_14108E230(Bound_14108E230&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_14108E230&&>(t.tArguments)) {}
};

struct FunctionImpl_14108E230 : FunctionImplBase, Bound_14108E230
{
    FunctionImpl_14108E230(Bound_14108E230&& t) : Bound_14108E230(static_cast<Bound_14108E230&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014107EA30
    void Invoke() override;   // 0x0000000141098E50
    void GetTypeInfo() override;   // 0x000000014007E920
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141098DD0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141098DE0
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_14108E230
{
    void* pUnknown00;                               // 0x00
    JobQueue_14108E230* pQueue;                     // 0x08

    void sub_000000014108E230(const Function_14007FF80& tCallback);
};

// Queues a call of 0x14108E3B0 with a copy of the callback.
// 0x000000014108E230
void Owner_14108E230::sub_000000014108E230(const Function_14007FF80& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_14108E230*)nullptr, Bound_14108E230(&sub_000000014108E3B0, this, tCallback));
    JobQueue_14108E230* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
