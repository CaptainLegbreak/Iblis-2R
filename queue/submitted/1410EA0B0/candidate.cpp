// iblis: std:c++17
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* AllocPayload_14008F8C0(size_t nSize)
{
    return sub_0000000140BB4BD0()->Allocate(nSize, 16);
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
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

// A string with a 16-byte buffer of its own.
struct String_000000014005D060
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long nBuffer0;                    // 0x18
    unsigned long long nBuffer1;                    // 0x20

    String_000000014005D060() : pData((char*)&nBuffer0), nSize(0), nCapacity(15), bNotOwned(1) { *pData = 0; }
    explicit String_000000014005D060(const char* sz) { sub_000000014005CDA0((String_140035890*)this, sz, *sz ? strlen(sz) : 0); }
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The same string as a local: its buffer is an array here.
struct LocalString_1410EA0B0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                               // 0x18

    LocalString_1410EA0B0() : pData(aBuffer), nSize(0), nCapacity(15), bNotOwned(1) { *pData = 0; }
    explicit LocalString_1410EA0B0(const char* sz) { sub_000000014005CDA0((String_140035890*)this, sz, *sz ? strlen(sz) : 0); }
    ~LocalString_1410EA0B0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    operator String_000000014005D060&&() { return static_cast<String_000000014005D060&&>(*(String_000000014005D060*)this); }
};

extern long g_0000000141D240E8;   // 0x0000000141D240E8

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1410EA0B0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_1410EA0B0;

// The callback as the job keeps it.
struct KeptCallback_1410EA0B0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1410EA0B0(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_1410EA0B0(KeptCallback_1410EA0B0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_1410EA0B0() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

void sub_00000001410E9840(Owner_1410EA0B0* pOwner, const String_000000014005D060& tName, const String_000000014005D060& tText, int nId, const Function_14008F8C0& tDone, const Function_14008F8C0& tFailed);   // 0x00000001410E9840

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleFailed_1410EA0B0
{
    KeptCallback_1410EA0B0 tFailed;   // 0x00

    TupleFailed_1410EA0B0(Function_14008F8C0&& tFailed_) : tFailed(static_cast<Function_14008F8C0&&>(tFailed_)) {}
    TupleFailed_1410EA0B0(TupleFailed_1410EA0B0&& t) : tFailed(static_cast<KeptCallback_1410EA0B0&&>(t.tFailed)) {}
};
struct TupleDone_1410EA0B0 : TupleFailed_1410EA0B0
{
    KeptCallback_1410EA0B0 tDone;   // 0x30

    TupleDone_1410EA0B0(Function_14008F8C0&& tDone_, Function_14008F8C0&& tFailed_) : TupleFailed_1410EA0B0(static_cast<Function_14008F8C0&&>(tFailed_)), tDone(static_cast<Function_14008F8C0&&>(tDone_)) {}
    TupleDone_1410EA0B0(TupleDone_1410EA0B0&& t) : TupleFailed_1410EA0B0(static_cast<TupleFailed_1410EA0B0&&>(t)), tDone(static_cast<KeptCallback_1410EA0B0&&>(t.tDone)) {}
};
struct TupleId_1410EA0B0 : TupleDone_1410EA0B0
{
    int nId;   // 0x58

    TupleId_1410EA0B0(int nId_, Function_14008F8C0&& tDone_, Function_14008F8C0&& tFailed_) : TupleDone_1410EA0B0(static_cast<Function_14008F8C0&&>(tDone_), static_cast<Function_14008F8C0&&>(tFailed_)), nId(nId_) {}
    TupleId_1410EA0B0(TupleId_1410EA0B0&& t) : TupleDone_1410EA0B0(static_cast<TupleDone_1410EA0B0&&>(t)), nId(t.nId) {}
};
struct TupleText_1410EA0B0 : TupleId_1410EA0B0
{
    String_000000014005D060 tText;   // 0x60

    TupleText_1410EA0B0(String_000000014005D060&& tText_, int nId_, Function_14008F8C0&& tDone_, Function_14008F8C0&& tFailed_) : TupleId_1410EA0B0(nId_, static_cast<Function_14008F8C0&&>(tDone_), static_cast<Function_14008F8C0&&>(tFailed_)), tText(static_cast<String_000000014005D060&&>(tText_)) {}
    TupleText_1410EA0B0(TupleText_1410EA0B0&& t) : TupleId_1410EA0B0(static_cast<TupleId_1410EA0B0&&>(t)), tText(static_cast<String_000000014005D060&&>(t.tText)) {}
};
struct TupleName_1410EA0B0 : TupleText_1410EA0B0
{
    String_000000014005D060 tName;   // 0x88

    TupleName_1410EA0B0(String_000000014005D060&& tName_, String_000000014005D060&& tText_, int nId_, Function_14008F8C0&& tDone_, Function_14008F8C0&& tFailed_) : TupleText_1410EA0B0(static_cast<String_000000014005D060&&>(tText_), nId_, static_cast<Function_14008F8C0&&>(tDone_), static_cast<Function_14008F8C0&&>(tFailed_)), tName(static_cast<String_000000014005D060&&>(tName_)) {}
    TupleName_1410EA0B0(TupleName_1410EA0B0&& t) : TupleText_1410EA0B0(static_cast<TupleText_1410EA0B0&&>(t)), tName(static_cast<String_000000014005D060&&>(t.tName)) {}
};
struct TupleOwner_1410EA0B0 : TupleName_1410EA0B0
{
    Owner_1410EA0B0* pOwner;   // 0xB0

    TupleOwner_1410EA0B0(Owner_1410EA0B0* pOwner_, String_000000014005D060&& tName_, String_000000014005D060&& tText_, int nId_, Function_14008F8C0&& tDone_, Function_14008F8C0&& tFailed_) : TupleName_1410EA0B0(static_cast<String_000000014005D060&&>(tName_), static_cast<String_000000014005D060&&>(tText_), nId_, static_cast<Function_14008F8C0&&>(tDone_), static_cast<Function_14008F8C0&&>(tFailed_)), pOwner(pOwner_) {}
    TupleOwner_1410EA0B0(TupleOwner_1410EA0B0&& t) : TupleName_1410EA0B0(static_cast<TupleName_1410EA0B0&&>(t)), pOwner(t.pOwner) {}
    ~TupleOwner_1410EA0B0();   // 0x00000001410EA2E0
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct Bound_1410EA0B0
{
    decltype(&sub_00000001410E9840) pfn;            // 0x00
    TupleOwner_1410EA0B0 tArguments;               // 0x08

    Bound_1410EA0B0(decltype(&sub_00000001410E9840) p, Owner_1410EA0B0* pOwner_, String_000000014005D060&& tName_, String_000000014005D060&& tText_, int nId_, Function_14008F8C0&& tDone_, Function_14008F8C0&& tFailed_)
        : pfn(p), tArguments(pOwner_, static_cast<String_000000014005D060&&>(tName_), static_cast<String_000000014005D060&&>(tText_), nId_, static_cast<Function_14008F8C0&&>(tDone_), static_cast<Function_14008F8C0&&>(tFailed_)) {}
    Bound_1410EA0B0(Bound_1410EA0B0&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_1410EA0B0&&>(t.tArguments)) {}
};

struct FunctionImpl_1410EA0B0 : FunctionImplBase, Bound_1410EA0B0
{
    FunctionImpl_1410EA0B0(Bound_1410EA0B0&& t) : Bound_1410EA0B0(static_cast<Bound_1410EA0B0&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001410EB000
    void Invoke() override;   // 0x00000001410EAB20
    void GetTypeInfo() override;   // 0x0000000140643030
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410EAA70
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410EAA80
    void* GetCallable() override;   // 0x000000014005F300
};

struct Owner_1410EA0B0
{
    void* pUnknown00;                               // 0x00
    JobQueue_1410EA0B0* pQueue;                            // 0x08

    __forceinline void Queue(LocalString_1410EA0B0 tName, LocalString_1410EA0B0 tText, int nId, Function_14008F8C0&& tDone, Function_14008F8C0&& tFailed)
    {
    Function_14008F8C0 tJob((FunctionImpl_1410EA0B0*)nullptr, Bound_1410EA0B0(&sub_00000001410E9840, this, tName, tText, nId, static_cast<Function_14008F8C0&&>(tDone), static_cast<Function_14008F8C0&&>(tFailed)));
    JobQueue_1410EA0B0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
    }

    int sub_00000001410EA0B0(const char* szName, Function_14008F8C0&& tFailed, Function_14008F8C0&& tDone);
};

// Queues a call of 0x1410E9840 with the name, an empty text and the two callbacks, and returns the number it got.
// 0x00000001410EA0B0
int Owner_1410EA0B0::sub_00000001410EA0B0(const char* szName, Function_14008F8C0&& tFailed, Function_14008F8C0&& tDone)
{
    const int nId = _InterlockedExchangeAdd(&g_0000000141D240E8, 1);
    LocalString_1410EA0B0 tText;
    LocalString_1410EA0B0 tName(szName);
    Function_14008F8C0 tJob((FunctionImpl_1410EA0B0*)nullptr, Bound_1410EA0B0(&sub_00000001410E9840, this, tName, tText, nId, static_cast<Function_14008F8C0&&>(tDone), static_cast<Function_14008F8C0&&>(tFailed)));
    JobQueue_1410EA0B0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
    return nId;
}
