// Wraps a copy of a message and a moved callback in a blz::function job, then appends the job to the owner's queue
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

extern const char g_00000001416EBEE0[];   // 0x00000001416EBEE0

// The protobuf message the job carries.
struct Message_141086BD0
{
    void** pVtbl;                               // 0x00
    void* p08;                                  // 0x08
    int nHasBits;                               // 0x10
    int nCachedSize;                            // 0x14
    void* p18;                                  // 0x18
    void* p20;                                  // 0x20

    Message_141086BD0(const Message_141086BD0& tOther) : pVtbl((void**)((char*)g_00000001416EBEE0)), p08(nullptr), nHasBits(0), nCachedSize(0), p18(nullptr), p20(nullptr)
    {
        MergeFrom(tOther);
    }
    ~Message_141086BD0();   // 0x000000014115FBA0
    void MergeFrom(const Message_141086BD0& tOther);   // 0x00000001411603B0
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_141086BD0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141086BD0;

struct __declspec(align(8)) Callable_141086BD0
{
    Owner_141086BD0* pOwner;                        // +0x00
    Message_141086BD0 tMessage;                  // +0x08
    Function_14007FF80 tCallback;                   // +0x30

    Callable_141086BD0(Owner_141086BD0* p, const Message_141086BD0& m, Function_14007FF80&& f) : pOwner(p), tMessage(m), tCallback(static_cast<Function_14007FF80&&>(f)) {}
    Callable_141086BD0(Callable_141086BD0&& o) : pOwner(o.pOwner), tMessage(o.tMessage), tCallback(static_cast<Function_14007FF80&&>(o.tCallback)) {}
};

struct FunctionImpl_141086BD0 : FunctionImplBase, Callable_141086BD0
{
	FunctionImpl_141086BD0(Callable_141086BD0&& tCallable) : Callable_141086BD0(static_cast<Callable_141086BD0&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014108C730
	void Invoke() override;   // 0x0000000141088A70
	void GetTypeInfo() override;   // 0x0000000140BF0430
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410889F0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141088A00
	void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_141086BD0
{
    void* pUnknown00;                               // 0x00
    JobQueue_141086BD0* pQueue;                     // 0x08

    void sub_0000000141086BD0(const Message_141086BD0& tMessage, Function_14007FF80&& tCallback);
};

// 0x0000000141086BD0
void Owner_141086BD0::sub_0000000141086BD0(const Message_141086BD0& tMessage, Function_14007FF80&& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_141086BD0*)nullptr, Callable_141086BD0(this, tMessage, static_cast<Function_14007FF80&&>(tCallback)));
    JobQueue_141086BD0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
