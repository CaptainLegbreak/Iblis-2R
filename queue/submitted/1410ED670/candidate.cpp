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
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417D2E00[];   // 0x00000001417D2E00

struct Message_00000001411C5AE0
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    unsigned long long f_18;                        // 0x18
    unsigned long long f_20;                        // 0x20

    __forceinline Message_00000001411C5AE0() : pVtbl(g_00000001417D2E00), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_20 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
    }
    __forceinline Message_00000001411C5AE0(const Message_00000001411C5AE0& from) : pVtbl(g_00000001417D2E00), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_20 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001411C5AE0& from);   // 0x00000001411C5AE0
    void set_18(unsigned long long n) { has_bits |= 1; f_18 = n; }
    void set_20(unsigned long long n) { has_bits |= 2; f_20 = n; }
};

// The message as this function builds it; its destructor is inlined.
struct LocalMessage_1410ED670
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned long long f_18;                        // 0x18
    unsigned long long f_20;                        // 0x20

    __forceinline LocalMessage_1410ED670() : pVtbl(g_00000001417D2E00), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_20 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~LocalMessage_1410ED670()
    {
        pVtbl = g_00000001417D2E00;
        sub_0000000140A7CCF0(&internal_metadata);
    }
    void set_18(unsigned long long n) { has_bits[0] |= 1; f_18 = n; }
    void set_20(unsigned long long n) { has_bits[0] |= 2; f_20 = n; }
    operator const Message_00000001411C5AE0&() const { return *(const Message_00000001411C5AE0*)this; }
};

struct Value_1410ED3D0;

struct ValueSpan_1410EE5F0
{
    const Value_1410ED3D0* pData;
    unsigned long long nCount;
};

struct ValueVector_1410EE5F0
{
    Value_1410ED3D0* pData;                         // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;

    ValueVector_1410EE5F0(const ValueSpan_1410EE5F0& tValues);   // 0x00000001410EE5F0
    ValueVector_1410EE5F0(ValueVector_1410EE5F0&& t);
};

struct Target_1410ED670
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

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1410ED670
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_1410ED670;

// The callback as the job keeps it.
struct KeptCallback_1410ED670
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1410ED670(const Function_14008F8C0& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    KeptCallback_1410ED670(const KeptCallback_1410ED670& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~KeptCallback_1410ED670() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

void sub_00000001410EDA30(Owner_1410ED670* pOwner, const Message_00000001411C5AE0& tMessage, const ValueVector_1410EE5F0& tValues, const Function_14008F8C0& tCallback);   // 0x00000001410EDA30
// iblis: differs each function here names its own owner type

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_1410ED670
{
    KeptCallback_1410ED670 tCallback;   // 0x00

    TupleCallback_1410ED670(const Function_14008F8C0& tCallback_) : tCallback(tCallback_) {}
    TupleCallback_1410ED670(TupleCallback_1410ED670&& t) : tCallback(static_cast<KeptCallback_1410ED670&&>(t.tCallback)) {}
};
struct TupleValues_1410ED670 : TupleCallback_1410ED670
{
    ValueVector_1410EE5F0 tValues;   // 0x28

    TupleValues_1410ED670(const ValueSpan_1410EE5F0& tValues_, const Function_14008F8C0& tCallback_) : TupleCallback_1410ED670(tCallback_), tValues(tValues_) {}
    TupleValues_1410ED670(TupleValues_1410ED670&& t) : TupleCallback_1410ED670(static_cast<TupleCallback_1410ED670&&>(t)), tValues(static_cast<ValueVector_1410EE5F0&&>(t.tValues)) {}
};
struct TupleMessage_1410ED670 : TupleValues_1410ED670
{
    Message_00000001411C5AE0 tMessage;   // 0x40

    TupleMessage_1410ED670(const Message_00000001411C5AE0& tMessage_, const ValueSpan_1410EE5F0& tValues_, const Function_14008F8C0& tCallback_) : TupleValues_1410ED670(tValues_, tCallback_), tMessage(tMessage_) {}
    TupleMessage_1410ED670(TupleMessage_1410ED670&& t);   // 0x00000001410EE890
    ~TupleMessage_1410ED670();   // 0x00000001410ED610
    // iblis: differs its own unit writes the destructor as a function of the object
};
struct TupleOwner_1410ED670 : TupleMessage_1410ED670
{
    Owner_1410ED670* pOwner;   // 0x68

    TupleOwner_1410ED670(Owner_1410ED670* pOwner_, const Message_00000001411C5AE0& tMessage_, const ValueSpan_1410EE5F0& tValues_, const Function_14008F8C0& tCallback_) : TupleMessage_1410ED670(tMessage_, tValues_, tCallback_), pOwner(pOwner_) {}
    TupleOwner_1410ED670(TupleOwner_1410ED670&& t) : TupleMessage_1410ED670(static_cast<TupleMessage_1410ED670&&>(t)), pOwner(t.pOwner) {}
};

struct Bound_1410ED670
{
    decltype(&sub_00000001410EDA30) pfn;            // 0x00
    TupleOwner_1410ED670 tArguments;               // 0x08

    Bound_1410ED670(decltype(&sub_00000001410EDA30) p, Owner_1410ED670* pOwner_, const Message_00000001411C5AE0& tMessage_, const ValueSpan_1410EE5F0& tValues_, const Function_14008F8C0& tCallback_)
        : pfn(p), tArguments(pOwner_, tMessage_, tValues_, tCallback_) {}
    Bound_1410ED670(Bound_1410ED670&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_1410ED670&&>(t.tArguments)) {}
};

struct FunctionImpl_1410ED670 : FunctionImplBase, Bound_1410ED670
{
    FunctionImpl_1410ED670(Bound_1410ED670&& t) : Bound_1410ED670(static_cast<Bound_1410ED670&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001410EE780
    void Invoke() override;   // 0x00000001410EE5D0
    void GetTypeInfo() override;   // 0x0000000140C6B500
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410EE4D0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410EE530
    void* GetCallable() override;   // 0x000000014005F300
};

struct Owner_1410ED670
{
    void* pUnknown00;                               // 0x00
    JobQueue_1410ED670* pQueue;                            // 0x08

    void sub_00000001410ED670(const Target_1410ED670& tTarget, const ValueSpan_1410EE5F0& tValues, const Function_14008F8C0& tCallback);
};

// Queues a call of 0x1410EDA30 with a message that names the target, copies of the values and the callback.
// 0x00000001410ED670
void Owner_1410ED670::sub_00000001410ED670(const Target_1410ED670& tTarget, const ValueSpan_1410EE5F0& tValues, const Function_14008F8C0& tCallback)
{
    LocalMessage_1410ED670 tMessage;
    if ((tTarget.nWord20 & 0xFFFFFF00) == 0 && tTarget.nWord20 != 0 && tTarget.nRegion != 0 && tTarget.nId != 0)
    {
        tMessage.set_18(0x200000000000000 | ((unsigned long long)tTarget.nProgram << 32) | tTarget.nRegion);
        tMessage.set_20(tTarget.nId);
    }
    Function_14008F8C0 tJob((FunctionImpl_1410ED670*)nullptr, Bound_1410ED670(&sub_00000001410EDA30, this, tMessage, tValues, tCallback));
    JobQueue_1410ED670* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
