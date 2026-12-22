// iblis: std:c++17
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
    Function_14008F8C0(Impl*, Callable tCallable) : nValue(1)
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
struct Owner_141100D60;
// The callback as the job keeps it.
struct KeptCallback_141100D60
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    KeptCallback_141100D60(const Function_14008F8C0& t);   // 0x000000014008D6F0
    KeptCallback_141100D60(KeptCallback_141100D60&& t) { sub_000000014006B8F0(&nValue, &t.nValue); }
    ~KeptCallback_141100D60() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};
template <int N> struct Placeholder_141100D60 {};
static const Placeholder_141100D60<1> tPlaceholder1{};
static const Placeholder_141100D60<2> tPlaceholder2{};
struct Runner_14113BF20;
struct Owner_141100D60
{
    char unk0x00[0x28];
    Runner_14113BF20* pRunner;                      // 0x28

    void sub_0000000141100D60(unsigned int nId, const Function_14008F8C0& tCallback);
};
struct StringView;
struct Callback_141100EA0;
struct Tokens_141100EA0
{
    void sub_0000000141100EA0(const int& nCode, const StringView& tText, const Callback_141100EA0& tCallback);   // 0x0000000141100EA0
};

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_141100D60
{
    KeptCallback_141100D60 tCallback;   // 0x00

    TupleCallback_141100D60(const Function_14008F8C0& tCallback_) : tCallback(tCallback_) {}
    TupleCallback_141100D60(TupleCallback_141100D60&& t) : tCallback(static_cast<KeptCallback_141100D60&&>(t.tCallback)) {}
};
struct TupleFirst_141100D60 : TupleCallback_141100D60
{
    Placeholder_141100D60<1> tFirst;   // 0x28

    TupleFirst_141100D60(const Placeholder_141100D60<1>& tFirst_, const Function_14008F8C0& tCallback_) : TupleCallback_141100D60(tCallback_), tFirst(tFirst_) {}
    TupleFirst_141100D60(TupleFirst_141100D60&& t) : TupleCallback_141100D60(static_cast<TupleCallback_141100D60&&>(t)), tFirst(static_cast<Placeholder_141100D60<1>&&>(t.tFirst)) {}
};
struct TupleSecond_141100D60 : TupleFirst_141100D60
{
    Placeholder_141100D60<2> tSecond;   // 0x30

    TupleSecond_141100D60(const Placeholder_141100D60<2>& tSecond_, const Placeholder_141100D60<1>& tFirst_, const Function_14008F8C0& tCallback_) : TupleFirst_141100D60(tFirst_, tCallback_), tSecond(tSecond_) {}
    TupleSecond_141100D60(TupleSecond_141100D60&& t) : TupleFirst_141100D60(static_cast<TupleFirst_141100D60&&>(t)), tSecond(static_cast<Placeholder_141100D60<2>&&>(t.tSecond)) {}
};
struct TupleOwner_141100D60 : TupleSecond_141100D60
{
    Owner_141100D60* pOwner;   // 0x38

    TupleOwner_141100D60(Owner_141100D60* pOwner_, const Placeholder_141100D60<2>& tSecond_, const Placeholder_141100D60<1>& tFirst_, const Function_14008F8C0& tCallback_) : TupleSecond_141100D60(tSecond_, tFirst_, tCallback_), pOwner(pOwner_) {}
    TupleOwner_141100D60(TupleOwner_141100D60&& t) : TupleSecond_141100D60(static_cast<TupleSecond_141100D60&&>(t)), pOwner(t.pOwner) {}
};

struct Bound_141100D60
{
    decltype(&Tokens_141100EA0::sub_0000000141100EA0) pfn;            // 0x00
    TupleOwner_141100D60 tArguments;               // 0x08

    Bound_141100D60(decltype(&Tokens_141100EA0::sub_0000000141100EA0) p, Owner_141100D60* pOwner_, const Placeholder_141100D60<2>& tSecond_, const Placeholder_141100D60<1>& tFirst_, const Function_14008F8C0& tCallback_)
        : pfn(p), tArguments(pOwner_, tSecond_, tFirst_, tCallback_) {}
    Bound_141100D60(Bound_141100D60&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_141100D60&&>(t.tArguments)) {}
};

struct FunctionImpl_141100D60 : FunctionImplBase, Bound_141100D60
{
    FunctionImpl_141100D60(Bound_141100D60&& t) : Bound_141100D60(static_cast<Bound_141100D60&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141102DF0
    void Invoke() override;   // 0x00000001410F7BF0
    void GetTypeInfo() override;   // 0x0000000140A5C7A0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141102190
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001411021F0
    void* GetCallable() override;   // 0x000000014005F300
};

void sub_000000014113BF20(Runner_14113BF20* pRunner, unsigned int nId, const Function_14008F8C0* pJob);   // 0x000000014113BF20

// Runs a job that calls 0x141100EA0 with the owner, two values of the runner's and the callback.
// 0x0000000141100D60
void Owner_141100D60::sub_0000000141100D60(unsigned int nId, const Function_14008F8C0& tCallback)
{
    Runner_14113BF20* pRunner = this->pRunner;
    Function_14008F8C0 tJob((FunctionImpl_141100D60*)nullptr, Bound_141100D60(&Tokens_141100EA0::sub_0000000141100EA0, this, tPlaceholder2, tPlaceholder1, tCallback));
    sub_000000014113BF20(pRunner, nId, &tJob);
}
