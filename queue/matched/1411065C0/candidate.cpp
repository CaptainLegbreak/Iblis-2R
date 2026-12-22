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
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct Message_00000001411765B0
{
    void** pVtbl;                               // 0x00
    void* pMetadata;                            // 0x08
    unsigned aHasBits;                          // 0x10
    int nCachedSize;                            // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20

    __forceinline Message_00000001411765B0(const Message_00000001411765B0& tOther) : pVtbl(g_00000001417CBF80), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        n20 = 0;
        n1C = 0;
        memset(&aHasBits, 0, sizeof(aHasBits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_00000001411765B0& tFrom);   // 0x00000001411765B0
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1411065C0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_1411065C0;

// The callback as the job keeps it.
struct KeptCallback_1411065C0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1411065C0(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_1411065C0(KeptCallback_1411065C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_1411065C0() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// What the job keeps: its owner, a copy of the message and the callback handed over.
struct Object_141106920
{
    Owner_1411065C0* pOwner;   // 0x00
    Message_00000001411765B0 tMessage;   // 0x08
    KeptCallback_1411065C0 tCallback;   // 0x30

    Object_141106920(Owner_1411065C0* pOwner_, const Message_00000001411765B0& tMessage_, Function_14008F8C0&& tCallback_)
        : pOwner(pOwner_), tMessage(tMessage_), tCallback(static_cast<Function_14008F8C0&&>(tCallback_)) {}
    Object_141106920(Object_141106920&& t)
        : pOwner(t.pOwner), tMessage(static_cast<Message_00000001411765B0&&>(t.tMessage)), tCallback(static_cast<KeptCallback_1411065C0&&>(t.tCallback)) {}
    ~Object_141106920();   // 0x0000000141106920
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_1411065C0 : FunctionImplBase, Object_141106920
{
    FunctionImpl_1411065C0(Object_141106920&& t) : Object_141106920(static_cast<Object_141106920&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141110030
    void Invoke() override;   // 0x000000014110E050
    void GetTypeInfo() override;   // 0x0000000140C6B880
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014110DFD0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014110DFE0
    void* GetCallable() override;   // 0x000000014005F300
};

// A callback that does nothing.
struct Nothing_1411065C0 {};
struct EmptyImpl_1411065C0 : FunctionImplBase, Nothing_1411065C0
{
    EmptyImpl_1411065C0(Nothing_1411065C0&& t) : Nothing_1411065C0(static_cast<Nothing_1411065C0&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
    void Invoke() override;   // 0x000000014005F410
    void GetTypeInfo() override;   // 0x000000014006C580
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014009A890
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014009A890
    void* GetCallable() override;   // 0x000000014005F300
};

struct Message_141E0F938
{
    char aUnknown00[0x20];
    Message_00000001411765B0* second_;              // 0x20

    static Message_141E0F938* default_instance_;   // 0x0000000141E0F938

    const Message_00000001411765B0& second() const { return second_ != nullptr ? *second_ : *default_instance_->second_; }
};

struct Owner_141106420
{
    void ResetMessage();   // 0x0000000141106420
};

struct Owner_1411065C0
{
    void* pUnknown00;                               // 0x00
    JobQueue_1411065C0* pQueue;                     // 0x08

    void sub_00000001411065C0(const Message_141E0F938& tEvent);
};

// Clears the owner's own message, then queues a job for the event's account with a callback that does nothing.
// 0x00000001411065C0
void Owner_1411065C0::sub_00000001411065C0(const Message_141E0F938& tEvent)
{
    ((Owner_141106420*)this)->ResetMessage();
    Function_14008F8C0 tNothing((EmptyImpl_1411065C0*)nullptr, Nothing_1411065C0());
    Function_14008F8C0 tJob((FunctionImpl_1411065C0*)nullptr, Object_141106920(this, tEvent.second(), static_cast<Function_14008F8C0&&>(tNothing)));
    JobQueue_1411065C0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
