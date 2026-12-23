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
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

struct Message_0000000141175800
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18
    int f_1C;                                       // 0x1C

    __forceinline Message_0000000141175800(const Message_0000000141175800& from) : pVtbl(g_00000001417CBD98), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    __forceinline ~Message_0000000141175800()
    {
        pVtbl = g_00000001417CBD98;
        sub_0000000140A7CCF0(&internal_metadata);
        pVtbl = (void**)((char*)g_000000014176C5F0);
    }
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_000000014005CDA0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10, negative: storage not owned
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    __forceinline String_000000014005CDA0(const String_000000014005CDA0& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1411215E0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_1411215E0;

// The callback as the job keeps it.
struct KeptCallback_1411215E0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1411215E0(const Function_14008F8C0& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    KeptCallback_1411215E0(const KeptCallback_1411215E0& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~KeptCallback_1411215E0() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

void sub_00000001411217F0(Owner_1411215E0* pOwner, const Message_0000000141175800& tFirst, const String_000000014005CDA0& tName, const Message_0000000141175800& tSecond, const String_000000014005CDA0& tSecondName, const Function_14008F8C0& tCallback);   // 0x00000001411217F0

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_1411215E0
{
    KeptCallback_1411215E0 tCallback;   // 0x00

    TupleCallback_1411215E0(const Function_14008F8C0& tCallback_) : tCallback(tCallback_) {}
    TupleCallback_1411215E0(TupleCallback_1411215E0&& t) : tCallback(static_cast<KeptCallback_1411215E0&&>(t.tCallback)) {}
};
struct TupleSecondName_1411215E0 : TupleCallback_1411215E0
{
    String_000000014005CDA0 tSecondName;   // 0x28

    TupleSecondName_1411215E0(const String_000000014005CDA0& tSecondName_, const Function_14008F8C0& tCallback_) : TupleCallback_1411215E0(tCallback_), tSecondName(tSecondName_) {}
    TupleSecondName_1411215E0(TupleSecondName_1411215E0&& t) : TupleCallback_1411215E0(static_cast<TupleCallback_1411215E0&&>(t)), tSecondName(static_cast<String_000000014005CDA0&&>(t.tSecondName)) {}
};
struct TupleSecond_1411215E0 : TupleSecondName_1411215E0
{
    Message_0000000141175800 tSecond;   // 0x50

    TupleSecond_1411215E0(const Message_0000000141175800& tSecond_, const String_000000014005CDA0& tSecondName_, const Function_14008F8C0& tCallback_) : TupleSecondName_1411215E0(tSecondName_, tCallback_), tSecond(tSecond_) {}
    TupleSecond_1411215E0(TupleSecond_1411215E0&& t) : TupleSecondName_1411215E0(static_cast<TupleSecondName_1411215E0&&>(t)), tSecond(static_cast<Message_0000000141175800&&>(t.tSecond)) {}
};
struct TupleName_1411215E0 : TupleSecond_1411215E0
{
    String_000000014005CDA0 tName;   // 0x78

    ~TupleName_1411215E0();   // 0x0000000141121790
    // iblis: differs its own unit writes the destructor as a function of the object
    TupleName_1411215E0(const String_000000014005CDA0& tName_, const Message_0000000141175800& tSecond_, const String_000000014005CDA0& tSecondName_, const Function_14008F8C0& tCallback_) : TupleSecond_1411215E0(tSecond_, tSecondName_, tCallback_), tName(tName_) {}
    TupleName_1411215E0(TupleName_1411215E0&& t) : TupleSecond_1411215E0(static_cast<TupleSecond_1411215E0&&>(t)), tName(static_cast<String_000000014005CDA0&&>(t.tName)) {}
};
struct TupleFirst_1411215E0 : TupleName_1411215E0
{
    Message_0000000141175800 tFirst;   // 0xA0

    TupleFirst_1411215E0(const Message_0000000141175800& tFirst_, const String_000000014005CDA0& tName_, const Message_0000000141175800& tSecond_, const String_000000014005CDA0& tSecondName_, const Function_14008F8C0& tCallback_) : TupleName_1411215E0(tName_, tSecond_, tSecondName_, tCallback_), tFirst(tFirst_) {}
    TupleFirst_1411215E0(TupleFirst_1411215E0&& t) : TupleName_1411215E0(static_cast<TupleName_1411215E0&&>(t)), tFirst(static_cast<Message_0000000141175800&&>(t.tFirst)) {}
};
struct TupleOwner_1411215E0 : TupleFirst_1411215E0
{
    Owner_1411215E0* pOwner;   // 0xC0

    TupleOwner_1411215E0(Owner_1411215E0* pOwner_, const Message_0000000141175800& tFirst_, const String_000000014005CDA0& tName_, const Message_0000000141175800& tSecond_, const String_000000014005CDA0& tSecondName_, const Function_14008F8C0& tCallback_) : TupleFirst_1411215E0(tFirst_, tName_, tSecond_, tSecondName_, tCallback_), pOwner(pOwner_) {}
    TupleOwner_1411215E0(TupleOwner_1411215E0&& t) : TupleFirst_1411215E0(static_cast<TupleFirst_1411215E0&&>(t)), pOwner(t.pOwner) {}
};

struct Bound_1411215E0
{
    decltype(&sub_00000001411217F0) pfn;            // 0x00
    TupleOwner_1411215E0 tArguments;               // 0x08

    Bound_1411215E0(decltype(&sub_00000001411217F0) p, Owner_1411215E0* pOwner_, const Message_0000000141175800& tFirst_, const String_000000014005CDA0& tName_, const Message_0000000141175800& tSecond_, const String_000000014005CDA0& tSecondName_, const Function_14008F8C0& tCallback_)
        : pfn(p), tArguments(pOwner_, tFirst_, tName_, tSecond_, tSecondName_, tCallback_) {}
    Bound_1411215E0(Bound_1411215E0&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_1411215E0&&>(t.tArguments)) {}
};

struct FunctionImpl_1411215E0
{
    void* pVtbl;                                    // 0x00
    unsigned long long aBound[0xC8 / 8];            // 0x08

    FunctionImpl_1411215E0(Bound_1411215E0&& t);   // 0x0000000141122B70
};

struct Owner_1411215E0
{
    void* pUnknown00;                               // 0x00
    JobQueue_1411215E0* pQueue;                            // 0x08

    void sub_00000001411215E0(const Message_0000000141175800& tFirst, const String_000000014005CDA0& tName, const Message_0000000141175800& tSecond, const String_000000014005CDA0& tSecondName, const Function_14008F8C0& tCallback);
};

// Queues a call of 0x1411217F0 with copies of the arguments.
// 0x00000001411215E0
void Owner_1411215E0::sub_00000001411215E0(const Message_0000000141175800& tFirst, const String_000000014005CDA0& tName, const Message_0000000141175800& tSecond, const String_000000014005CDA0& tSecondName, const Function_14008F8C0& tCallback)
{
    Function_14008F8C0 tJob((FunctionImpl_1411215E0*)nullptr, Bound_1411215E0(&sub_00000001411217F0, this, tFirst, tName, tSecond, tSecondName, tCallback));
    JobQueue_1411215E0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
