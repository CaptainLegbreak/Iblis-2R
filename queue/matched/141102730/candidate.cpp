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
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_000000014005CDA0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10, negative: storage not owned
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    String_000000014005CDA0() {}
    __forceinline String_000000014005CDA0(const String_000000014005CDA0& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
};

struct Record_1410FE5D0;
Record_1410FE5D0* sub_00000001410FE5D0(Record_1410FE5D0* pThis, const Record_1410FE5D0* pOther);   // 0x00000001410FE5D0

// Four strings and a value.
struct Values_141102730
{
    String_000000014005CDA0 tFirst;                 // 0x00
    String_000000014005CDA0 tSecond;                // 0x28
    String_000000014005CDA0 tThird;                 // 0x50
    unsigned long long nValue;                      // 0x78
    String_000000014005CDA0 tFourth;                // 0x80

    Values_141102730(const Values_141102730& t) { sub_00000001410FE5D0(reinterpret_cast<Record_1410FE5D0*>(this), reinterpret_cast<const Record_1410FE5D0*>(&t)); }
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_141102730
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141102730;

void sub_0000000141101190(Owner_141102730* pOwner, const Values_141102730& tValues, const String_000000014005CDA0& tName);   // 0x0000000141101190
// iblis: differs its own unit names only what it reads of the arguments

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleName_141102730
{
    String_000000014005CDA0 tName;   // 0x00

    TupleName_141102730(const String_000000014005CDA0& tName_) : tName(tName_) {}
    TupleName_141102730(TupleName_141102730&& t) : tName(static_cast<String_000000014005CDA0&&>(t.tName)) {}
};
struct TupleValues_141102730 : TupleName_141102730
{
    Values_141102730 tValues;   // 0x28

    TupleValues_141102730(const Values_141102730& tValues_, const String_000000014005CDA0& tName_) : TupleName_141102730(tName_), tValues(tValues_) {}
    TupleValues_141102730(TupleValues_141102730&& t) : TupleName_141102730(static_cast<TupleName_141102730&&>(t)), tValues(static_cast<Values_141102730&&>(t.tValues)) {}
};
struct Record_1410FEE00 : TupleValues_141102730
{
    Owner_141102730* pOwner;   // 0xD0

    Record_1410FEE00(Owner_141102730* const& pOwner_, const Values_141102730& tValues_, const String_000000014005CDA0& tName_) : TupleValues_141102730(tValues_, tName_), pOwner(pOwner_) {}
    Record_1410FEE00(Record_1410FEE00&& t) : TupleValues_141102730(static_cast<TupleValues_141102730&&>(t)), pOwner(t.pOwner) {}
    ~Record_1410FEE00();   // 0x00000001410FEE00
    // iblis: differs its own unit has the fields the destructor needs
};

struct Bound_141102730
{
    decltype(&sub_0000000141101190) pfn;            // 0x00
    Record_1410FEE00 tArguments;               // 0x08

    Bound_141102730(decltype(&sub_0000000141101190) p, Owner_141102730* const& pOwner_, const Values_141102730& tValues_, const String_000000014005CDA0& tName_)
        : pfn(p), tArguments(pOwner_, tValues_, tName_) {}
    Bound_141102730(Bound_141102730&& t) : pfn(t.pfn), tArguments(static_cast<Record_1410FEE00&&>(t.tArguments)) {}
};

struct FunctionImpl_141102730
{
    void* pVtbl;                                    // 0x00
    unsigned long long aBound[0xE0 / 8];            // 0x08

    FunctionImpl_141102730(Bound_141102730&& t);   // 0x0000000141102990
};

struct Owner_141102730
{
    void* pUnknown00;                               // 0x00
    JobQueue_141102730* pQueue;                            // 0x08
};

// What the callback holds that this function answers: something it doesn't use here, the owner and the values.
struct Callback_141102730
{
    void* pUnknown00;                               // 0x00
    Owner_141102730* pOwner;                        // 0x08
    Values_141102730 tValues;                       // 0x10

    void sub_0000000141102730(void* pUnused, const String_000000014005CDA0& tName);
};

// Queues a call of 0x141101190 on the owner's queue with copies of the values and the name.
// 0x0000000141102730
void Callback_141102730::sub_0000000141102730(void* pUnused, const String_000000014005CDA0& tName)
{
    Owner_141102730* pOwner = this->pOwner;
    Function_14008F8C0 tJob((FunctionImpl_141102730*)nullptr, Bound_141102730(&sub_0000000141101190, this->pOwner, tValues, tName));
    JobQueue_141102730* pQueue = pOwner->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
