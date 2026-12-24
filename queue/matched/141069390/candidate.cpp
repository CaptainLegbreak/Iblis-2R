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
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416E5810[];   // 0x00000001416E5810

struct Message_0000000141141380
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    unsigned long long f_18;                        // 0x18
    unsigned long long f_20;                        // 0x20

    __forceinline Message_0000000141141380() : pVtbl(g_00000001416E5810), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_20 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
    }
    __forceinline Message_0000000141141380(const Message_0000000141141380& from) : pVtbl(g_00000001416E5810), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_20 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141141380& from);   // 0x0000000141141380
    void set_18(unsigned long long n) { has_bits |= 1; f_18 = n; }
    void set_20(unsigned long long n) { has_bits |= 2; f_20 = n; }
};

// The message as this function builds it; its destructor is inlined.
struct LocalMessage_141069390
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned long long f_18;                        // 0x18
    unsigned long long f_20;                        // 0x20

    __forceinline LocalMessage_141069390() : pVtbl(g_00000001416E5810), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_20 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~LocalMessage_141069390()
    {
        pVtbl = g_00000001416E5810;
        sub_0000000140A02FE0(&internal_metadata);
    }
    void set_18(unsigned long long n) { has_bits[0] |= 1; f_18 = n; }
    void set_20(unsigned long long n) { has_bits[0] |= 2; f_20 = n; }
    operator const Message_0000000141141380&() const { return *(const Message_0000000141141380*)this; }
};

struct Value_1410690F0;

struct ValueSpan_14106A310
{
    const Value_1410690F0* pData;
    unsigned long long nCount;
};

struct ValueVector_14106A310
{
    Value_1410690F0* pData;                         // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;

    ValueVector_14106A310(const ValueSpan_14106A310& tValues);   // 0x000000014106A310
    ValueVector_14106A310(ValueVector_14106A310&& t);
};

struct Target_141069390
{
    char aUnknown00[0x18];
    unsigned int nId;                               // 0x18
    unsigned int nRegion;                           // 0x1C
    union
    {
        unsigned int nWord20;                       // 0x20
        struct { unsigned int nProgram : 24; unsigned int nHigh : 8; };
    };
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_141069390
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141069390;

// The callback as the job keeps it.
struct KeptCallback_141069390
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141069390(const Function_14007FF80& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    KeptCallback_141069390(const KeptCallback_141069390& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~KeptCallback_141069390() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

void sub_0000000141069750(Owner_141069390* pOwner, const Message_0000000141141380& tMessage, const ValueVector_14106A310& tValues, const Function_14007FF80& tCallback);   // 0x0000000141069750
// iblis: differs each function here names its own owner type

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_141069390
{
    KeptCallback_141069390 tCallback;   // 0x00

    TupleCallback_141069390(const Function_14007FF80& tCallback_) : tCallback(tCallback_) {}
    TupleCallback_141069390(TupleCallback_141069390&& t) : tCallback(static_cast<KeptCallback_141069390&&>(t.tCallback)) {}
};
struct TupleValues_141069390 : TupleCallback_141069390
{
    ValueVector_14106A310 tValues;   // 0x28

    TupleValues_141069390(const ValueSpan_14106A310& tValues_, const Function_14007FF80& tCallback_) : TupleCallback_141069390(tCallback_), tValues(tValues_) {}
    TupleValues_141069390(TupleValues_141069390&& t) : TupleCallback_141069390(static_cast<TupleCallback_141069390&&>(t)), tValues(static_cast<ValueVector_14106A310&&>(t.tValues)) {}
};
struct TupleMessage_141069390 : TupleValues_141069390
{
    Message_0000000141141380 tMessage;   // 0x40

    TupleMessage_141069390(const Message_0000000141141380& tMessage_, const ValueSpan_14106A310& tValues_, const Function_14007FF80& tCallback_) : TupleValues_141069390(tValues_, tCallback_), tMessage(tMessage_) {}
    TupleMessage_141069390(TupleMessage_141069390&& t);   // 0x000000014106A5B0
    ~TupleMessage_141069390();   // 0x0000000141069330
    // iblis: differs its own unit writes the destructor as a function of the object
};
struct TupleOwner_141069390 : TupleMessage_141069390
{
    Owner_141069390* pOwner;   // 0x68

    TupleOwner_141069390(Owner_141069390* pOwner_, const Message_0000000141141380& tMessage_, const ValueSpan_14106A310& tValues_, const Function_14007FF80& tCallback_) : TupleMessage_141069390(tMessage_, tValues_, tCallback_), pOwner(pOwner_) {}
    TupleOwner_141069390(TupleOwner_141069390&& t) : TupleMessage_141069390(static_cast<TupleMessage_141069390&&>(t)), pOwner(t.pOwner) {}
};

struct Bound_141069390
{
    decltype(&sub_0000000141069750) pfn;            // 0x00
    TupleOwner_141069390 tArguments;               // 0x08

    Bound_141069390(decltype(&sub_0000000141069750) p, Owner_141069390* pOwner_, const Message_0000000141141380& tMessage_, const ValueSpan_14106A310& tValues_, const Function_14007FF80& tCallback_)
        : pfn(p), tArguments(pOwner_, tMessage_, tValues_, tCallback_) {}
    Bound_141069390(Bound_141069390&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_141069390&&>(t.tArguments)) {}
};

struct FunctionImpl_141069390 : FunctionImplBase, Bound_141069390
{
    FunctionImpl_141069390(Bound_141069390&& t) : Bound_141069390(static_cast<Bound_141069390&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014106A4A0
    void Invoke() override;   // 0x000000014106A2F0
    void GetTypeInfo() override;   // 0x0000000140BF00B0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014106A1F0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014106A250
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_141069390
{
    void* pUnknown00;                               // 0x00
    JobQueue_141069390* pQueue;                            // 0x08

    void sub_0000000141069390(const Target_141069390& tTarget, const ValueSpan_14106A310& tValues, const Function_14007FF80& tCallback);
};

// Queues a call of 0x141069750 with a message that names the target, copies of the values and the callback.
// 0x0000000141069390
void Owner_141069390::sub_0000000141069390(const Target_141069390& tTarget, const ValueSpan_14106A310& tValues, const Function_14007FF80& tCallback)
{
    LocalMessage_141069390 tMessage;
    if ((tTarget.nWord20 & 0xFFFFFF00) == 0 && tTarget.nWord20 != 0 && tTarget.nRegion != 0 && tTarget.nId != 0)
    {
        tMessage.set_18(0x200000000000000 | ((unsigned long long)tTarget.nProgram << 32) | tTarget.nRegion);
        tMessage.set_20(tTarget.nId);
    }
    Function_14007FF80 tJob((FunctionImpl_141069390*)nullptr, Bound_141069390(&sub_0000000141069750, this, tMessage, tValues, tCallback));
    JobQueue_141069390* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
