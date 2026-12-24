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
    Function_14007FF80(Impl*, Callable tCallable) : nValue(1)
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
struct Owner_14107C990;
// The callback as the job keeps it.
struct KeptCallback_14107C990
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    KeptCallback_14107C990(const Function_14007FF80& t);   // 0x000000014007E0E0
    KeptCallback_14107C990(KeptCallback_14107C990&& t) { sub_00000001400660D0(&nValue, &t.nValue); }
    ~KeptCallback_14107C990() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};
template <int N> struct Placeholder_14107C990 {};
static const Placeholder_14107C990<1> tPlaceholder1{};
static const Placeholder_14107C990<2> tPlaceholder2{};
struct Runner_1410B78E0;
struct Owner_14107C990
{
    char unk0x00[0x28];
    Runner_1410B78E0* pRunner;                      // 0x28

    void sub_000000014107C990(unsigned int nId, const Function_14007FF80& tCallback);
};
struct StringView;
struct Callback_14107CAD0;
struct Tokens_14107CAD0
{
    void sub_000000014107CAD0(const int& nCode, const StringView& tText, const Callback_14107CAD0& tCallback);   // 0x000000014107CAD0
};

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_14107C990
{
    KeptCallback_14107C990 tCallback;   // 0x00

    TupleCallback_14107C990(const Function_14007FF80& tCallback_) : tCallback(tCallback_) {}
    TupleCallback_14107C990(TupleCallback_14107C990&& t) : tCallback(static_cast<KeptCallback_14107C990&&>(t.tCallback)) {}
};
struct TupleFirst_14107C990 : TupleCallback_14107C990
{
    Placeholder_14107C990<1> tFirst;   // 0x28

    TupleFirst_14107C990(const Placeholder_14107C990<1>& tFirst_, const Function_14007FF80& tCallback_) : TupleCallback_14107C990(tCallback_), tFirst(tFirst_) {}
    TupleFirst_14107C990(TupleFirst_14107C990&& t) : TupleCallback_14107C990(static_cast<TupleCallback_14107C990&&>(t)), tFirst(static_cast<Placeholder_14107C990<1>&&>(t.tFirst)) {}
};
struct TupleSecond_14107C990 : TupleFirst_14107C990
{
    Placeholder_14107C990<2> tSecond;   // 0x30

    TupleSecond_14107C990(const Placeholder_14107C990<2>& tSecond_, const Placeholder_14107C990<1>& tFirst_, const Function_14007FF80& tCallback_) : TupleFirst_14107C990(tFirst_, tCallback_), tSecond(tSecond_) {}
    TupleSecond_14107C990(TupleSecond_14107C990&& t) : TupleFirst_14107C990(static_cast<TupleFirst_14107C990&&>(t)), tSecond(static_cast<Placeholder_14107C990<2>&&>(t.tSecond)) {}
};
struct TupleOwner_14107C990 : TupleSecond_14107C990
{
    Owner_14107C990* pOwner;   // 0x38

    TupleOwner_14107C990(Owner_14107C990* pOwner_, const Placeholder_14107C990<2>& tSecond_, const Placeholder_14107C990<1>& tFirst_, const Function_14007FF80& tCallback_) : TupleSecond_14107C990(tSecond_, tFirst_, tCallback_), pOwner(pOwner_) {}
    TupleOwner_14107C990(TupleOwner_14107C990&& t) : TupleSecond_14107C990(static_cast<TupleSecond_14107C990&&>(t)), pOwner(t.pOwner) {}
};

struct Bound_14107C990
{
    decltype(&Tokens_14107CAD0::sub_000000014107CAD0) pfn;            // 0x00
    TupleOwner_14107C990 tArguments;               // 0x08

    Bound_14107C990(decltype(&Tokens_14107CAD0::sub_000000014107CAD0) p, Owner_14107C990* pOwner_, const Placeholder_14107C990<2>& tSecond_, const Placeholder_14107C990<1>& tFirst_, const Function_14007FF80& tCallback_)
        : pfn(p), tArguments(pOwner_, tSecond_, tFirst_, tCallback_) {}
    Bound_14107C990(Bound_14107C990&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_14107C990&&>(t.tArguments)) {}
};

struct FunctionImpl_14107C990 : FunctionImplBase, Bound_14107C990
{
    FunctionImpl_14107C990(Bound_14107C990&& t) : Bound_14107C990(static_cast<Bound_14107C990&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014107EA30
    void Invoke() override;   // 0x0000000141073850
    void GetTypeInfo() override;   // 0x00000001409E9AB0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014107DDD0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014107DE30
    void* GetCallable() override;   // 0x000000014005F0E0
};

void sub_00000001410B78E0(Runner_1410B78E0* pRunner, unsigned int nId, const Function_14007FF80* pJob);   // 0x00000001410B78E0

// Runs a job that calls 0x14107CAD0 with the owner, two values of the runner's and the callback.
// 0x000000014107C990
void Owner_14107C990::sub_000000014107C990(unsigned int nId, const Function_14007FF80& tCallback)
{
    Runner_1410B78E0* pRunner = this->pRunner;
    Function_14007FF80 tJob((FunctionImpl_14107C990*)nullptr, Bound_14107C990(&Tokens_14107CAD0::sub_000000014107CAD0, this, tPlaceholder2, tPlaceholder1, tCallback));
    sub_00000001410B78E0(pRunner, nId, &tJob);
}
