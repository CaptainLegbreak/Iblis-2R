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
extern void* g_00000001416F3A18[];   // 0x00000001416F3A18

struct Message_000000014119FAD0
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18
    int f_1C;                                       // 0x1C
    unsigned int f_20;                              // 0x20, a program code

    __forceinline Message_000000014119FAD0(const Message_000000014119FAD0& from) : pVtbl(g_00000001416F3A18), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_1C = 0;
        f_20 = 0x656E5553;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_000000014119FAD0& from);   // 0x000000014119FAD0
};
struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_1410719B0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_1410719B0;

// The callback as the job keeps it.
struct KeptCallback_1410719B0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1410719B0(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_1410719B0(KeptCallback_1410719B0&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_1410719B0() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

void sub_0000000141071BB0(Owner_1410719B0* pOwner, const Message_000000014119FAD0& tMessage, const Function_14007FF80& tCallback, bool bValue);   // 0x0000000141071BB0

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleFlag_1410719B0
{
    bool bValue;                                    // 0x00

    TupleFlag_1410719B0(bool b) : bValue(b) {}
    TupleFlag_1410719B0(TupleFlag_1410719B0&& t) : bValue(t.bValue) {}
};
struct TupleCallback_1410719B0 : TupleFlag_1410719B0
{
    KeptCallback_1410719B0 tCallback;               // 0x08

    TupleCallback_1410719B0(Function_14007FF80&& f, bool b) : TupleFlag_1410719B0(b), tCallback(static_cast<Function_14007FF80&&>(f)) {}
    TupleCallback_1410719B0(TupleCallback_1410719B0&& t) : TupleFlag_1410719B0(static_cast<TupleFlag_1410719B0&&>(t)), tCallback(static_cast<KeptCallback_1410719B0&&>(t.tCallback)) {}
};
struct TupleMessage_1410719B0 : TupleCallback_1410719B0
{
    Message_000000014119FAD0 tMessage;              // 0x30

    TupleMessage_1410719B0(const Message_000000014119FAD0& m, Function_14007FF80&& f, bool b) : TupleCallback_1410719B0(static_cast<Function_14007FF80&&>(f), b), tMessage(m) {}
    TupleMessage_1410719B0(TupleMessage_1410719B0&& t) : TupleCallback_1410719B0(static_cast<TupleCallback_1410719B0&&>(t)), tMessage(static_cast<Message_000000014119FAD0&&>(t.tMessage)) {}
};
struct D2Object141071B50Strc : TupleMessage_1410719B0
{
    Owner_1410719B0* pOwner;                        // 0x58

    D2Object141071B50Strc(Owner_1410719B0* o, const Message_000000014119FAD0& m, Function_14007FF80&& f, bool b) : TupleMessage_1410719B0(m, static_cast<Function_14007FF80&&>(f), b), pOwner(o) {}
    D2Object141071B50Strc(D2Object141071B50Strc&& t) : TupleMessage_1410719B0(static_cast<TupleMessage_1410719B0&&>(t)), pOwner(t.pOwner) {}
    ~D2Object141071B50Strc();   // 0x0000000141071B50
    // iblis: differs its own unit writes the destructor as a function of the object
};
struct Bound_1410719B0
{
    decltype(&sub_0000000141071BB0) pfn;            // 0x00
    D2Object141071B50Strc tArguments;               // 0x08

    Bound_1410719B0(decltype(&sub_0000000141071BB0) p, Owner_1410719B0* o, const Message_000000014119FAD0& m, Function_14007FF80&& f, bool b) : pfn(p), tArguments(o, m, static_cast<Function_14007FF80&&>(f), b) {}
    Bound_1410719B0(Bound_1410719B0&& t) : pfn(t.pfn), tArguments(static_cast<D2Object141071B50Strc&&>(t.tArguments)) {}
};

struct FunctionImpl_1410719B0 : FunctionImplBase, Bound_1410719B0
{
    FunctionImpl_1410719B0(Bound_1410719B0&& t) : Bound_1410719B0(static_cast<Bound_1410719B0&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141073AB0
    void Invoke() override;   // 0x0000000141073900
    void GetTypeInfo() override;   // 0x0000000140BF1E70
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141073860
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141073870
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_1410719B0
{
    void* pUnknown00;                               // 0x00
    JobQueue_1410719B0* pQueue;                     // 0x08

    void sub_00000001410719B0(const Message_000000014119FAD0& tMessage, Function_14007FF80&& tCallback);
};

// Queues a call of 0x141071BB0 that keeps a copy of the message and takes over the callback.
// 0x00000001410719B0
void Owner_1410719B0::sub_00000001410719B0(const Message_000000014119FAD0& tMessage, Function_14007FF80&& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_1410719B0*)nullptr, Bound_1410719B0(&sub_0000000141071BB0, this, tMessage, static_cast<Function_14007FF80&&>(tCallback), true));
    JobQueue_1410719B0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
