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
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005CDB0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10, negative: storage not owned
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    String_000000014005CDB0() {}
    __forceinline String_000000014005CDB0(const String_000000014005CDB0& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
};

struct Record_14107A130;
Record_14107A130* sub_000000014107A130(Record_14107A130* pThis, const Record_14107A130* pOther);   // 0x000000014107A130

// Four strings and a value.
struct Values_14107E370
{
    String_000000014005CDB0 tFirst;                 // 0x00
    String_000000014005CDB0 tSecond;                // 0x28
    String_000000014005CDB0 tThird;                 // 0x50
    unsigned long long nValue;                      // 0x78
    String_000000014005CDB0 tFourth;                // 0x80

    Values_14107E370(const Values_14107E370& t) { sub_000000014107A130(reinterpret_cast<Record_14107A130*>(this), reinterpret_cast<const Record_14107A130*>(&t)); }
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_14107E370
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_14107E370;

void sub_000000014107CDC0(Owner_14107E370* pOwner, const Values_14107E370& tValues, const String_000000014005CDB0& tName);   // 0x000000014107CDC0
// iblis: differs its own unit names only what it reads of the arguments

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleName_14107E370
{
    String_000000014005CDB0 tName;   // 0x00

    TupleName_14107E370(const String_000000014005CDB0& tName_) : tName(tName_) {}
    TupleName_14107E370(TupleName_14107E370&& t) : tName(static_cast<String_000000014005CDB0&&>(t.tName)) {}
};
struct TupleValues_14107E370 : TupleName_14107E370
{
    Values_14107E370 tValues;   // 0x28

    TupleValues_14107E370(const Values_14107E370& tValues_, const String_000000014005CDB0& tName_) : TupleName_14107E370(tName_), tValues(tValues_) {}
    TupleValues_14107E370(TupleValues_14107E370&& t) : TupleName_14107E370(static_cast<TupleName_14107E370&&>(t)), tValues(static_cast<Values_14107E370&&>(t.tValues)) {}
};
struct Record_14107A850 : TupleValues_14107E370
{
    Owner_14107E370* pOwner;   // 0xD0

    Record_14107A850(Owner_14107E370* const& pOwner_, const Values_14107E370& tValues_, const String_000000014005CDB0& tName_) : TupleValues_14107E370(tValues_, tName_), pOwner(pOwner_) {}
    Record_14107A850(Record_14107A850&& t) : TupleValues_14107E370(static_cast<TupleValues_14107E370&&>(t)), pOwner(t.pOwner) {}
    ~Record_14107A850();   // 0x000000014107A850
    // iblis: differs its own unit has the fields the destructor needs
};

struct Bound_14107E370
{
    decltype(&sub_000000014107CDC0) pfn;            // 0x00
    Record_14107A850 tArguments;               // 0x08

    Bound_14107E370(decltype(&sub_000000014107CDC0) p, Owner_14107E370* const& pOwner_, const Values_14107E370& tValues_, const String_000000014005CDB0& tName_)
        : pfn(p), tArguments(pOwner_, tValues_, tName_) {}
    Bound_14107E370(Bound_14107E370&& t) : pfn(t.pfn), tArguments(static_cast<Record_14107A850&&>(t.tArguments)) {}
};

struct FunctionImpl_14107E370
{
    void* pVtbl;                                    // 0x00
    unsigned long long aBound[0xE0 / 8];            // 0x08

    FunctionImpl_14107E370(Bound_14107E370&& t);   // 0x000000014107E5D0
};

struct Owner_14107E370
{
    void* pUnknown00;                               // 0x00
    JobQueue_14107E370* pQueue;                            // 0x08
};

// What the callback holds that this function answers: something it doesn't use here, the owner and the values.
struct Callback_14107E370
{
    void* pUnknown00;                               // 0x00
    Owner_14107E370* pOwner;                        // 0x08
    Values_14107E370 tValues;                       // 0x10

    void sub_000000014107E370(void* pUnused, const String_000000014005CDB0& tName);
};

// Queues a call of 0x14107CDC0 on the owner's queue with copies of the values and the name.
// 0x000000014107E370
void Callback_14107E370::sub_000000014107E370(void* pUnused, const String_000000014005CDB0& tName)
{
    Owner_14107E370* pOwner = this->pOwner;
    Function_14007FF80 tJob((FunctionImpl_14107E370*)nullptr, Bound_14107E370(&sub_000000014107CDC0, this->pOwner, tValues, tName));
    JobQueue_14107E370* pQueue = pOwner->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
