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
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0

struct Message_0000000141224340
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18
    int f_1C;                                       // 0x1C
    unsigned int f_20;                              // 0x20, a program code

    __forceinline Message_0000000141224340(const Message_0000000141224340& from) : pVtbl(g_00000001417E0FB0), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_1C = 0;
        f_20 = 0x656E5553;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141224340& from);   // 0x0000000141224340
};
struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1410F5D50
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_1410F5D50;

// The callback as the job keeps it.
struct KeptCallback_1410F5D50
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1410F5D50(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_1410F5D50(KeptCallback_1410F5D50&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_1410F5D50() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

void sub_00000001410F5F50(Owner_1410F5D50* pOwner, const Message_0000000141224340& tMessage, const Function_14008F8C0& tCallback, bool bValue);   // 0x00000001410F5F50

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleFlag_1410F5D50
{
    bool bValue;                                    // 0x00

    TupleFlag_1410F5D50(bool b) : bValue(b) {}
    TupleFlag_1410F5D50(TupleFlag_1410F5D50&& t) : bValue(t.bValue) {}
};
struct TupleCallback_1410F5D50 : TupleFlag_1410F5D50
{
    KeptCallback_1410F5D50 tCallback;               // 0x08

    TupleCallback_1410F5D50(Function_14008F8C0&& f, bool b) : TupleFlag_1410F5D50(b), tCallback(static_cast<Function_14008F8C0&&>(f)) {}
    TupleCallback_1410F5D50(TupleCallback_1410F5D50&& t) : TupleFlag_1410F5D50(static_cast<TupleFlag_1410F5D50&&>(t)), tCallback(static_cast<KeptCallback_1410F5D50&&>(t.tCallback)) {}
};
struct TupleMessage_1410F5D50 : TupleCallback_1410F5D50
{
    Message_0000000141224340 tMessage;              // 0x30

    TupleMessage_1410F5D50(const Message_0000000141224340& m, Function_14008F8C0&& f, bool b) : TupleCallback_1410F5D50(static_cast<Function_14008F8C0&&>(f), b), tMessage(m) {}
    TupleMessage_1410F5D50(TupleMessage_1410F5D50&& t) : TupleCallback_1410F5D50(static_cast<TupleCallback_1410F5D50&&>(t)), tMessage(static_cast<Message_0000000141224340&&>(t.tMessage)) {}
};
struct D2Object1410F5EF0Strc : TupleMessage_1410F5D50
{
    Owner_1410F5D50* pOwner;                        // 0x58

    D2Object1410F5EF0Strc(Owner_1410F5D50* o, const Message_0000000141224340& m, Function_14008F8C0&& f, bool b) : TupleMessage_1410F5D50(m, static_cast<Function_14008F8C0&&>(f), b), pOwner(o) {}
    D2Object1410F5EF0Strc(D2Object1410F5EF0Strc&& t) : TupleMessage_1410F5D50(static_cast<TupleMessage_1410F5D50&&>(t)), pOwner(t.pOwner) {}
    ~D2Object1410F5EF0Strc();   // 0x00000001410F5EF0
    // iblis: differs its own unit writes the destructor as a function of the object
};
struct Bound_1410F5D50
{
    decltype(&sub_00000001410F5F50) pfn;            // 0x00
    D2Object1410F5EF0Strc tArguments;               // 0x08

    Bound_1410F5D50(decltype(&sub_00000001410F5F50) p, Owner_1410F5D50* o, const Message_0000000141224340& m, Function_14008F8C0&& f, bool b) : pfn(p), tArguments(o, m, static_cast<Function_14008F8C0&&>(f), b) {}
    Bound_1410F5D50(Bound_1410F5D50&& t) : pfn(t.pfn), tArguments(static_cast<D2Object1410F5EF0Strc&&>(t.tArguments)) {}
};

struct FunctionImpl_1410F5D50 : FunctionImplBase, Bound_1410F5D50
{
    FunctionImpl_1410F5D50(Bound_1410F5D50&& t) : Bound_1410F5D50(static_cast<Bound_1410F5D50&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001410F7E50
    void Invoke() override;   // 0x00000001410F7CA0
    void GetTypeInfo() override;   // 0x0000000140C6D2C0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410F7C00
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410F7C10
    void* GetCallable() override;   // 0x000000014005F300
};

struct Owner_1410F5D50
{
    void* pUnknown00;                               // 0x00
    JobQueue_1410F5D50* pQueue;                     // 0x08

    void sub_00000001410F5D50(const Message_0000000141224340& tMessage, Function_14008F8C0&& tCallback);
};

// Queues a call of 0x1410F5F50 that keeps a copy of the message and takes over the callback.
// 0x00000001410F5D50
void Owner_1410F5D50::sub_00000001410F5D50(const Message_0000000141224340& tMessage, Function_14008F8C0&& tCallback)
{
    Function_14008F8C0 tJob((FunctionImpl_1410F5D50*)nullptr, Bound_1410F5D50(&sub_00000001410F5F50, this, tMessage, static_cast<Function_14008F8C0&&>(tCallback), true));
    JobQueue_1410F5D50* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
