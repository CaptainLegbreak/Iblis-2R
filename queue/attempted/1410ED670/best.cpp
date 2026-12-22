// Turns a game account handle into the service's entity id, binds it with a copy of a message list and a callback in a
// blz::function job, then appends the job to the owner's queue under its lock and wakes one waiting worker.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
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
    unsigned long long n1, n2, n3, n4;

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14008F8C0(const Function_14008F8C0& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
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

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Job_14008F8C0
{
    unsigned long long nValue;
    unsigned char aInline[0x20];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Job_14008F8C0(const Job_14008F8C0& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
    }
    template <class Impl, class Callable>
    Job_14008F8C0(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14008F8C0(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Job_14008F8C0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Value_1410ED3D0;
struct ValueSpan_1410EE5F0
{
    const Value_1410ED3D0* pData;
    unsigned long long nCount;
};
struct ValueVector_1410EE5F0
{
    Value_1410ED3D0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ValueVector_1410EE5F0(const ValueSpan_1410EE5F0& tValues);   // 0x00000001410EE5F0
};

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_00000001417D2E00[];   // 0x00000001417D2E00

// The generated protobuf message EntityId.
struct EntityId_1411C5AE0
{
    const void* pVtbl;                          // 0x00
    void* _unknown_fields_;                     // 0x08
    unsigned int _has_bits_;                 // 0x10
    int _cached_size_;                          // 0x14
    unsigned long long high_;                   // 0x18
    unsigned long long low_;                    // 0x20

    __forceinline EntityId_1411C5AE0() : pVtbl(g_00000001417D2E00), _unknown_fields_(0) { SharedCtor(); }
    __forceinline EntityId_1411C5AE0(const EntityId_1411C5AE0& from) : pVtbl(g_00000001417D2E00), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    __forceinline void SharedCtor()
    {
        _cached_size_ = 0;
        high_ = 0;
        low_ = 0;
        ::memset(&_has_bits_, 0, sizeof(_has_bits_));
    }
    __forceinline void set_high(unsigned long long n) { _has_bits_ |= 1u; high_ = n; }
    __forceinline void set_low(unsigned long long n) { _has_bits_ |= 2u; low_ = n; }
    void MergeFrom(const EntityId_1411C5AE0& from);   // 0x00000001411C5AE0
};
struct LocalEntityId_1410ED670 : EntityId_1411C5AE0
{
    char aNone[0];
    __forceinline ~LocalEntityId_1410ED670()
    {
        pVtbl = g_00000001417D2E00;
        sub_0000000140A7CCF0(&_unknown_fields_);
    }
};

// What the job was given: the callback, the messages and the account.
struct Arguments_1410ED670
{
    Function_14008F8C0 tCallback;               // 0x00
    ValueVector_1410EE5F0 tValues;              // 0x28
    EntityId_1411C5AE0 tAccount;                // 0x40

    __forceinline Arguments_1410ED670(const EntityId_1411C5AE0& a, const ValueSpan_1410EE5F0& v, const Function_14008F8C0& f) : tCallback(f), tValues(v), tAccount(a) {}
    Arguments_1410ED670(Arguments_1410ED670&& tOther);   // 0x00000001410EE890
    ~Arguments_1410ED670();   // 0x00000001410ED610
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1410EF910
{
    void* pUnknown00;                           // 0x00
    unsigned char tJobs[0x20];                  // 0x08
    _RTL_SRWLOCK tLock;                         // 0x28
    _RTL_CONDITION_VARIABLE tWake;              // 0x30
};

struct AccountHandle_1410ED670
{
    char _pad00[0x18];
    unsigned int nId;                           // 0x18
    unsigned int nProgram;                      // 0x1C
    unsigned int nRegion;                       // 0x20

    __forceinline bool IsValid() const { return !(nRegion & 0xFFFFFF00) && nRegion && nProgram && nId; }
};

struct Owner_1410ED670;
void sub_00000001410EDA30(Owner_1410ED670* pOwner, const EntityId_1411C5AE0* pAccount, const ValueVector_1410EE5F0* pValues, const Function_14008F8C0* pCallback);   // 0x00000001410EDA30

struct Callable_1410ED670
{
    void (*pfnCall)(Owner_1410ED670*, const EntityId_1411C5AE0*, const ValueVector_1410EE5F0*, const Function_14008F8C0*);   // 0x00
    Arguments_1410ED670 tArguments;             // 0x08
    Owner_1410ED670* pOwner;                    // 0x70

    __forceinline Callable_1410ED670(Owner_1410ED670* p, const EntityId_1411C5AE0& a, const ValueSpan_1410EE5F0& v, const Function_14008F8C0& f)
        : pfnCall(sub_00000001410EDA30), tArguments(a, v, f), pOwner(p) {}
    __forceinline Callable_1410ED670(Callable_1410ED670&& tOther)
        : pfnCall(tOther.pfnCall), tArguments(static_cast<Arguments_1410ED670&&>(tOther.tArguments)), pOwner(tOther.pOwner) {}
};
struct FunctionImpl_1410ED670 : FunctionImplBase, Callable_1410ED670
{
	__forceinline FunctionImpl_1410ED670(Callable_1410ED670&& tCallable) : Callable_1410ED670(static_cast<Callable_1410ED670&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x00000001410EE780
	void Invoke() override;   // 0x00000001410EE5D0
	void GetTypeInfo() override;   // 0x0000000140C6B500
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410EE4D0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410EE530
	void* GetCallable() override;   // 0x000000014005F300
};

struct Owner_1410ED670
{
    void* pUnknown00;                           // 0x00
    JobQueue_1410EF910* pQueue;                 // 0x08

    void sub_00000001410ED670(const AccountHandle_1410ED670& tHandle, const ValueSpan_1410EE5F0& tValues, const Function_14008F8C0& tCallback);
};

// 0x00000001410ED670
void Owner_1410ED670::sub_00000001410ED670(const AccountHandle_1410ED670& tHandle, const ValueSpan_1410EE5F0& tValues, const Function_14008F8C0& tCallback)
{
    LocalEntityId_1410ED670 tAccount;
    if (tHandle.IsValid())
    {
        tAccount.set_high((unsigned long long)(tHandle.nRegion & 0xFFFFFF) << 32 | tHandle.nProgram | 0x200000000000000ull);
        tAccount.set_low(tHandle.nId);
    }
    Job_14008F8C0 tJob((FunctionImpl_1410ED670*)nullptr, Callable_1410ED670(this, tAccount, tValues, tCallback));
    JobQueue_1410EF910* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Job_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock); if (this->pQueue) { _ReadWriteBarrier(); }
    WakeConditionVariable(&pQueue->tWake);
}
