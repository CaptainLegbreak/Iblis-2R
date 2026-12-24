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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007FF80(size_t nSize)
{
    return sub_0000000140B3AC60()->Allocate(nSize, 16);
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
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

// A string with a 16-byte buffer of its own.
struct String_000000014005D040
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long nBuffer0;                    // 0x18
    unsigned long long nBuffer1;                    // 0x20

    String_000000014005D040() : pData((char*)&nBuffer0), nSize(0), nCapacity(15), bNotOwned(1) { *pData = 0; }
    explicit String_000000014005D040(const char* sz) { sub_000000014005CDB0((String_1400357E0*)this, sz, *sz ? strlen(sz) : 0); }
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The same string as a local: its buffer is an array here.
struct LocalString_141065DE0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                               // 0x18

    LocalString_141065DE0() : pData(aBuffer), nSize(0), nCapacity(15), bNotOwned(1) { *pData = 0; }
    explicit LocalString_141065DE0(const char* sz) { sub_000000014005CDB0((String_1400357E0*)this, sz, *sz ? strlen(sz) : 0); }
    ~LocalString_141065DE0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    operator String_000000014005D040&&() { return static_cast<String_000000014005D040&&>(*(String_000000014005D040*)this); }
};

extern long g_0000000141C34EC8;   // 0x0000000141C34EC8

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_141065DE0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141065DE0;

// The callback as the job keeps it.
struct KeptCallback_141065DE0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141065DE0(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_141065DE0(KeptCallback_141065DE0&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_141065DE0() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

void sub_0000000141065570(Owner_141065DE0* pOwner, const String_000000014005D040& tName, const String_000000014005D040& tText, int nId, const Function_14007FF80& tDone, const Function_14007FF80& tFailed);   // 0x0000000141065570

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleFailed_141065DE0
{
    KeptCallback_141065DE0 tFailed;   // 0x00

    TupleFailed_141065DE0(Function_14007FF80&& tFailed_) : tFailed(static_cast<Function_14007FF80&&>(tFailed_)) {}
    TupleFailed_141065DE0(TupleFailed_141065DE0&& t) : tFailed(static_cast<KeptCallback_141065DE0&&>(t.tFailed)) {}
};
struct TupleDone_141065DE0 : TupleFailed_141065DE0
{
    KeptCallback_141065DE0 tDone;   // 0x30

    TupleDone_141065DE0(Function_14007FF80&& tDone_, Function_14007FF80&& tFailed_) : TupleFailed_141065DE0(static_cast<Function_14007FF80&&>(tFailed_)), tDone(static_cast<Function_14007FF80&&>(tDone_)) {}
    TupleDone_141065DE0(TupleDone_141065DE0&& t) : TupleFailed_141065DE0(static_cast<TupleFailed_141065DE0&&>(t)), tDone(static_cast<KeptCallback_141065DE0&&>(t.tDone)) {}
};
struct TupleId_141065DE0 : TupleDone_141065DE0
{
    int nId;   // 0x58

    TupleId_141065DE0(int nId_, Function_14007FF80&& tDone_, Function_14007FF80&& tFailed_) : TupleDone_141065DE0(static_cast<Function_14007FF80&&>(tDone_), static_cast<Function_14007FF80&&>(tFailed_)), nId(nId_) {}
    TupleId_141065DE0(TupleId_141065DE0&& t) : TupleDone_141065DE0(static_cast<TupleDone_141065DE0&&>(t)), nId(t.nId) {}
};
struct TupleText_141065DE0 : TupleId_141065DE0
{
    String_000000014005D040 tText;   // 0x60

    TupleText_141065DE0(String_000000014005D040&& tText_, int nId_, Function_14007FF80&& tDone_, Function_14007FF80&& tFailed_) : TupleId_141065DE0(nId_, static_cast<Function_14007FF80&&>(tDone_), static_cast<Function_14007FF80&&>(tFailed_)), tText(static_cast<String_000000014005D040&&>(tText_)) {}
    TupleText_141065DE0(TupleText_141065DE0&& t) : TupleId_141065DE0(static_cast<TupleId_141065DE0&&>(t)), tText(static_cast<String_000000014005D040&&>(t.tText)) {}
};
struct TupleName_141065DE0 : TupleText_141065DE0
{
    String_000000014005D040 tName;   // 0x88

    TupleName_141065DE0(String_000000014005D040&& tName_, String_000000014005D040&& tText_, int nId_, Function_14007FF80&& tDone_, Function_14007FF80&& tFailed_) : TupleText_141065DE0(static_cast<String_000000014005D040&&>(tText_), nId_, static_cast<Function_14007FF80&&>(tDone_), static_cast<Function_14007FF80&&>(tFailed_)), tName(static_cast<String_000000014005D040&&>(tName_)) {}
    TupleName_141065DE0(TupleName_141065DE0&& t) : TupleText_141065DE0(static_cast<TupleText_141065DE0&&>(t)), tName(static_cast<String_000000014005D040&&>(t.tName)) {}
};
struct TupleOwner_141065DE0 : TupleName_141065DE0
{
    Owner_141065DE0* pOwner;   // 0xB0

    TupleOwner_141065DE0(Owner_141065DE0* pOwner_, String_000000014005D040&& tName_, String_000000014005D040&& tText_, int nId_, Function_14007FF80&& tDone_, Function_14007FF80&& tFailed_) : TupleName_141065DE0(static_cast<String_000000014005D040&&>(tName_), static_cast<String_000000014005D040&&>(tText_), nId_, static_cast<Function_14007FF80&&>(tDone_), static_cast<Function_14007FF80&&>(tFailed_)), pOwner(pOwner_) {}
    TupleOwner_141065DE0(TupleOwner_141065DE0&& t) : TupleName_141065DE0(static_cast<TupleName_141065DE0&&>(t)), pOwner(t.pOwner) {}
    ~TupleOwner_141065DE0();   // 0x0000000141066010
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct Bound_141065DE0
{
    decltype(&sub_0000000141065570) pfn;            // 0x00
    TupleOwner_141065DE0 tArguments;               // 0x08

    Bound_141065DE0(decltype(&sub_0000000141065570) p, Owner_141065DE0* pOwner_, String_000000014005D040&& tName_, String_000000014005D040&& tText_, int nId_, Function_14007FF80&& tDone_, Function_14007FF80&& tFailed_)
        : pfn(p), tArguments(pOwner_, static_cast<String_000000014005D040&&>(tName_), static_cast<String_000000014005D040&&>(tText_), nId_, static_cast<Function_14007FF80&&>(tDone_), static_cast<Function_14007FF80&&>(tFailed_)) {}
    Bound_141065DE0(Bound_141065DE0&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_141065DE0&&>(t.tArguments)) {}
};

struct FunctionImpl_141065DE0 : FunctionImplBase, Bound_141065DE0
{
    FunctionImpl_141065DE0(Bound_141065DE0&& t) : Bound_141065DE0(static_cast<Bound_141065DE0&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141066D30
    void Invoke() override;   // 0x0000000141066850
    void GetTypeInfo() override;   // 0x00000001405D36C0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410667A0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410667B0
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_141065DE0
{
    void* pUnknown00;                               // 0x00
    JobQueue_141065DE0* pQueue;                            // 0x08

    __forceinline void Queue(LocalString_141065DE0 tName, LocalString_141065DE0 tText, int nId, Function_14007FF80&& tDone, Function_14007FF80&& tFailed)
    {
    Function_14007FF80 tJob((FunctionImpl_141065DE0*)nullptr, Bound_141065DE0(&sub_0000000141065570, this, tName, tText, nId, static_cast<Function_14007FF80&&>(tDone), static_cast<Function_14007FF80&&>(tFailed)));
    JobQueue_141065DE0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
    }

    int sub_0000000141065DE0(const char* szName, Function_14007FF80&& tFailed, Function_14007FF80&& tDone);
};

// Queues a call of 0x141065570 with the name, an empty text and the two callbacks, and returns the number it got.
// 0x0000000141065DE0
int Owner_141065DE0::sub_0000000141065DE0(const char* szName, Function_14007FF80&& tFailed, Function_14007FF80&& tDone)
{
    const int nId = _InterlockedExchangeAdd(&g_0000000141C34EC8, 1);
    LocalString_141065DE0 tText;
    LocalString_141065DE0 tName(szName);
    Function_14007FF80 tJob((FunctionImpl_141065DE0*)nullptr, Bound_141065DE0(&sub_0000000141065570, this, tName, tText, nId, static_cast<Function_14007FF80&&>(tDone), static_cast<Function_14007FF80&&>(tFailed)));
    JobQueue_141065DE0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
    return nId;
}
