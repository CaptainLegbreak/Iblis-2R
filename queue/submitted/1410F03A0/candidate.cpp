// Wraps a copy of a message list and a callback in a blz::function job, then appends the job to the owner's queue
// under its lock and wakes one waiting worker.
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
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14008F8C0(const Function_14008F8C0& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
    }
    template <class Impl, class Callable>
    Function_14008F8C0(Impl*, Callable tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14008F8C0(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(tCallable);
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

struct Value_1410ED3D0;

struct ValueSpan_1410F3B00
{
    const Value_1410ED3D0* pData;
    unsigned long long nCount;
};

struct ValueVector_1410F3B00
{
    Value_1410ED3D0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ValueVector_1410F3B00(const ValueSpan_1410F3B00& tValues);   // 0x00000001410F3B00
    ValueVector_1410F3B00(const ValueVector_1410F3B00& tOther);   // 0x00000001410F3B00
    ~ValueVector_1410F3B00();   // 0x0000000140C0A610
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1410F03A0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_1410F03A0;

struct Callable_1410F03A0
{
    Owner_1410F03A0* pOwner;                        // +0x00
    ValueVector_1410F3B00 tValues;                  // +0x08
    Function_14008F8C0 tCallback;                   // +0x20

    Callable_1410F03A0(Owner_1410F03A0* p, const ValueSpan_1410F3B00& v, const Function_14008F8C0& f) : pOwner(p), tValues(v), tCallback(f) {}
};

struct FunctionImpl_1410F03A0 : FunctionImplBase, Callable_1410F03A0
{
	FunctionImpl_1410F03A0(const Callable_1410F03A0& tCallable) : Callable_1410F03A0(tCallable) {}
	void* Destroy(unsigned int nFlags) override;   // 0x00000001410F56A0
	void Invoke() override;   // 0x00000001410F5220
	void GetTypeInfo() override;   // 0x0000000140A5C7A0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410F5160
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410F51C0
	void* GetCallable() override;   // 0x000000014005F300
};

struct Owner_1410F03A0
{
    void* pUnknown00;                               // 0x00
    JobQueue_1410F03A0* pQueue;                     // 0x08

    void sub_00000001410F03A0(const ValueSpan_1410F3B00& tValues, const Function_14008F8C0& tCallback);
};

// 0x00000001410F03A0
void Owner_1410F03A0::sub_00000001410F03A0(const ValueSpan_1410F3B00& tValues, const Function_14008F8C0& tCallback)
{
    Function_14008F8C0 tJob((FunctionImpl_1410F03A0*)nullptr, Callable_1410F03A0(this, tValues, tCallback));
    JobQueue_1410F03A0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
