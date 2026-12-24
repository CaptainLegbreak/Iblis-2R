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
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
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
    __forceinline ~Message_00000001410F1350()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(&internal_metadata);
        pVtbl = (void**)((char*)g_000000014167F0C8);
    }
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005CDB0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10, negative: storage not owned
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    __forceinline String_000000014005CDB0(const String_000000014005CDB0& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_14109CEB0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_14109CEB0;

// The callback as the job keeps it.
struct KeptCallback_14109CEB0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_14109CEB0(const Function_14007FF80& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    KeptCallback_14109CEB0(const KeptCallback_14109CEB0& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~KeptCallback_14109CEB0() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

void sub_000000014109D0C0(Owner_14109CEB0* pOwner, const Message_00000001410F1350& tFirst, const String_000000014005CDB0& tName, const Message_00000001410F1350& tSecond, const String_000000014005CDB0& tSecondName, const Function_14007FF80& tCallback);   // 0x000000014109D0C0

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_14109CEB0
{
    KeptCallback_14109CEB0 tCallback;   // 0x00

    TupleCallback_14109CEB0(const Function_14007FF80& tCallback_) : tCallback(tCallback_) {}
    TupleCallback_14109CEB0(TupleCallback_14109CEB0&& t) : tCallback(static_cast<KeptCallback_14109CEB0&&>(t.tCallback)) {}
};
struct TupleSecondName_14109CEB0 : TupleCallback_14109CEB0
{
    String_000000014005CDB0 tSecondName;   // 0x28

    TupleSecondName_14109CEB0(const String_000000014005CDB0& tSecondName_, const Function_14007FF80& tCallback_) : TupleCallback_14109CEB0(tCallback_), tSecondName(tSecondName_) {}
    TupleSecondName_14109CEB0(TupleSecondName_14109CEB0&& t) : TupleCallback_14109CEB0(static_cast<TupleCallback_14109CEB0&&>(t)), tSecondName(static_cast<String_000000014005CDB0&&>(t.tSecondName)) {}
};
struct TupleSecond_14109CEB0 : TupleSecondName_14109CEB0
{
    Message_00000001410F1350 tSecond;   // 0x50

    TupleSecond_14109CEB0(const Message_00000001410F1350& tSecond_, const String_000000014005CDB0& tSecondName_, const Function_14007FF80& tCallback_) : TupleSecondName_14109CEB0(tSecondName_, tCallback_), tSecond(tSecond_) {}
    TupleSecond_14109CEB0(TupleSecond_14109CEB0&& t) : TupleSecondName_14109CEB0(static_cast<TupleSecondName_14109CEB0&&>(t)), tSecond(static_cast<Message_00000001410F1350&&>(t.tSecond)) {}
};
struct TupleName_14109CEB0 : TupleSecond_14109CEB0
{
    String_000000014005CDB0 tName;   // 0x78

    ~TupleName_14109CEB0();   // 0x000000014109D060
    // iblis: differs its own unit writes the destructor as a function of the object
    TupleName_14109CEB0(const String_000000014005CDB0& tName_, const Message_00000001410F1350& tSecond_, const String_000000014005CDB0& tSecondName_, const Function_14007FF80& tCallback_) : TupleSecond_14109CEB0(tSecond_, tSecondName_, tCallback_), tName(tName_) {}
    TupleName_14109CEB0(TupleName_14109CEB0&& t) : TupleSecond_14109CEB0(static_cast<TupleSecond_14109CEB0&&>(t)), tName(static_cast<String_000000014005CDB0&&>(t.tName)) {}
};
struct TupleFirst_14109CEB0 : TupleName_14109CEB0
{
    Message_00000001410F1350 tFirst;   // 0xA0

    TupleFirst_14109CEB0(const Message_00000001410F1350& tFirst_, const String_000000014005CDB0& tName_, const Message_00000001410F1350& tSecond_, const String_000000014005CDB0& tSecondName_, const Function_14007FF80& tCallback_) : TupleName_14109CEB0(tName_, tSecond_, tSecondName_, tCallback_), tFirst(tFirst_) {}
    TupleFirst_14109CEB0(TupleFirst_14109CEB0&& t) : TupleName_14109CEB0(static_cast<TupleName_14109CEB0&&>(t)), tFirst(static_cast<Message_00000001410F1350&&>(t.tFirst)) {}
};
struct TupleOwner_14109CEB0 : TupleFirst_14109CEB0
{
    Owner_14109CEB0* pOwner;   // 0xC0

    TupleOwner_14109CEB0(Owner_14109CEB0* pOwner_, const Message_00000001410F1350& tFirst_, const String_000000014005CDB0& tName_, const Message_00000001410F1350& tSecond_, const String_000000014005CDB0& tSecondName_, const Function_14007FF80& tCallback_) : TupleFirst_14109CEB0(tFirst_, tName_, tSecond_, tSecondName_, tCallback_), pOwner(pOwner_) {}
    TupleOwner_14109CEB0(TupleOwner_14109CEB0&& t) : TupleFirst_14109CEB0(static_cast<TupleFirst_14109CEB0&&>(t)), pOwner(t.pOwner) {}
};

struct Bound_14109CEB0
{
    decltype(&sub_000000014109D0C0) pfn;            // 0x00
    TupleOwner_14109CEB0 tArguments;               // 0x08

    Bound_14109CEB0(decltype(&sub_000000014109D0C0) p, Owner_14109CEB0* pOwner_, const Message_00000001410F1350& tFirst_, const String_000000014005CDB0& tName_, const Message_00000001410F1350& tSecond_, const String_000000014005CDB0& tSecondName_, const Function_14007FF80& tCallback_)
        : pfn(p), tArguments(pOwner_, tFirst_, tName_, tSecond_, tSecondName_, tCallback_) {}
    Bound_14109CEB0(Bound_14109CEB0&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_14109CEB0&&>(t.tArguments)) {}
};

struct FunctionImpl_14109CEB0
{
    void* pVtbl;                                    // 0x00
    unsigned long long aBound[0xC8 / 8];            // 0x08

    FunctionImpl_14109CEB0(Bound_14109CEB0&& t);   // 0x000000014109E440
};

struct Owner_14109CEB0
{
    void* pUnknown00;                               // 0x00
    JobQueue_14109CEB0* pQueue;                            // 0x08

    void sub_000000014109CEB0(const Message_00000001410F1350& tFirst, const String_000000014005CDB0& tName, const Message_00000001410F1350& tSecond, const String_000000014005CDB0& tSecondName, const Function_14007FF80& tCallback);
};

// Queues a call of 0x14109D0C0 with copies of the arguments.
// 0x000000014109CEB0
void Owner_14109CEB0::sub_000000014109CEB0(const Message_00000001410F1350& tFirst, const String_000000014005CDB0& tName, const Message_00000001410F1350& tSecond, const String_000000014005CDB0& tSecondName, const Function_14007FF80& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_14109CEB0*)nullptr, Bound_14109CEB0(&sub_000000014109D0C0, this, tFirst, tName, tSecond, tSecondName, tCallback));
    JobQueue_14109CEB0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
