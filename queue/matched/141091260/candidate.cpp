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
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8

struct Message_00000001410F1350
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18
    int f_1C;                                       // 0x1C

    __forceinline Message_00000001410F1350(const Message_00000001410F1350& from) : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_141091260
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141091260;

void sub_0000000141091460(Owner_141091260* pOwner, const Message_00000001410F1350& tMessage, const Function_14007FF80& tCallback);   // 0x0000000141091460

// The callback as the job keeps it.
struct KeptCallback_141091260
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141091260(const Function_14007FF80& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    KeptCallback_141091260(const KeptCallback_141091260& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~KeptCallback_141091260() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_141091260
{
    KeptCallback_141091260 tCallback;               // 0x00

    TupleCallback_141091260(const Function_14007FF80& f) : tCallback(f) {}
    TupleCallback_141091260(TupleCallback_141091260&& t) : tCallback(static_cast<KeptCallback_141091260&&>(t.tCallback)) {}
};
struct TupleMessage_141091260 : TupleCallback_141091260
{
    Message_00000001410F1350 tMessage;              // 0x28

    TupleMessage_141091260(const Message_00000001410F1350& m, const Function_14007FF80& f) : TupleCallback_141091260(f), tMessage(m) {}
    TupleMessage_141091260(TupleMessage_141091260&& t)
        : TupleCallback_141091260(static_cast<TupleCallback_141091260&&>(t)), tMessage(static_cast<Message_00000001410F1350&&>(t.tMessage)) {}
};
struct TupleOwner_141091260 : TupleMessage_141091260
{
    Owner_141091260* pOwner;                        // 0x48

    TupleOwner_141091260(Owner_141091260* o, const Message_00000001410F1350& m, const Function_14007FF80& f) : TupleMessage_141091260(m, f), pOwner(o) {}
    TupleOwner_141091260(TupleOwner_141091260&& t) : TupleMessage_141091260(static_cast<TupleMessage_141091260&&>(t)), pOwner(t.pOwner) {}
};

struct Object_141091400
{
    decltype(&sub_0000000141091460) pfn;            // 0x00
    TupleOwner_141091260 tArguments;                // 0x08

    Object_141091400(decltype(&sub_0000000141091460) p, Owner_141091260* o, const Message_00000001410F1350& m, const Function_14007FF80& f) : pfn(p), tArguments(o, m, f) {}
    Object_141091400(Object_141091400&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_141091260&&>(t.tArguments)) {}
    ~Object_141091400();   // 0x0000000141091400
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_141091260 : FunctionImplBase, Object_141091400
{
    FunctionImpl_141091260(Object_141091400&& t) : Object_141091400(static_cast<Object_141091400&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141099AD0
    void Invoke() override;   // 0x0000000141097A60
    void GetTypeInfo() override;   // 0x0000000140BF0430
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410979C0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410979D0
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_141091260
{
    void* pUnknown00;                               // 0x00
    JobQueue_141091260* pQueue;                     // 0x08

    void sub_0000000141091260(const Message_00000001410F1350& tMessage, const Function_14007FF80& tCallback);
};

// Queues a call of 0x141091460 with copies of the message and the callback.
// 0x0000000141091260
void Owner_141091260::sub_0000000141091260(const Message_00000001410F1350& tMessage, const Function_14007FF80& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_141091260*)nullptr, Object_141091400(&sub_0000000141091460, this, tMessage, tCallback));
    JobQueue_141091260* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
