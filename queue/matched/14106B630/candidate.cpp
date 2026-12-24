// Wraps a callback and a copy of a message list in a blz::function job, then appends the job to the owner's queue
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
    template <class Impl, class Callable>
    Function_14007FF80(Impl*, Callable tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14007FF80(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(tCallable);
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

struct Value_1410690F0;

struct ValueSpan_14106F820
{
    const Value_1410690F0* pData;
    unsigned long long nCount;
};

struct ValueVector_14106F820
{
    Value_1410690F0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ValueVector_14106F820(const ValueSpan_14106F820& tValues);   // 0x000000014106F820
    ValueVector_14106F820(const ValueVector_14106F820& tOther);   // 0x000000014106F820
    ~ValueVector_14106F820();   // 0x0000000140B8F940
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_14106B630
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_14106B630;

struct Callable_14106B630
{
    Owner_14106B630* pOwner;                        // +0x00
    Function_14007FF80 tCallback;                   // +0x08
    ValueVector_14106F820 tValues;                  // +0x30

    Callable_14106B630(Owner_14106B630* p, const Function_14007FF80& f, const ValueSpan_14106F820& v) : pOwner(p), tCallback(f), tValues(v) {}
};

struct FunctionImpl_14106B630 : FunctionImplBase, Callable_14106B630
{
	FunctionImpl_14106B630(const Callable_14106B630& tCallable) : Callable_14106B630(tCallable) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000141071200
	void Invoke() override;   // 0x00000001410710A0
	void GetTypeInfo() override;   // 0x00000001409E9AB0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141070FE0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141071040
	void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_14106B630
{
    void* pUnknown00;                               // 0x00
    JobQueue_14106B630* pQueue;                     // 0x08

    void sub_000000014106B630(const ValueSpan_14106F820& tValues, const Function_14007FF80& tCallback);
};

// 0x000000014106B630
void Owner_14106B630::sub_000000014106B630(const ValueSpan_14106F820& tValues, const Function_14007FF80& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_14106B630*)nullptr, Callable_14106B630(this, tCallback, tValues));
    JobQueue_14106B630* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
