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
extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct Message_00000001410F2100
{
    void** pVtbl;                               // 0x00
    void* pMetadata;                            // 0x08
    unsigned aHasBits;                          // 0x10
    int nCachedSize;                            // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20

    __forceinline Message_00000001410F2100(const Message_00000001410F2100& tOther) : pVtbl(g_00000001416DE220), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        n20 = 0;
        n1C = 0;
        memset(&aHasBits, 0, sizeof(aHasBits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_00000001410F2100& tFrom);   // 0x00000001410F2100
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_141082200
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141082200;

// The callback as the job keeps it.
struct KeptCallback_141082200
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141082200(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_141082200(KeptCallback_141082200&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_141082200() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: its owner, a copy of the message and the callback handed over.
struct Object_141082560
{
    Owner_141082200* pOwner;   // 0x00
    Message_00000001410F2100 tMessage;   // 0x08
    KeptCallback_141082200 tCallback;   // 0x30

    Object_141082560(Owner_141082200* pOwner_, const Message_00000001410F2100& tMessage_, Function_14007FF80&& tCallback_)
        : pOwner(pOwner_), tMessage(tMessage_), tCallback(static_cast<Function_14007FF80&&>(tCallback_)) {}
    Object_141082560(Object_141082560&& t)
        : pOwner(t.pOwner), tMessage(static_cast<Message_00000001410F2100&&>(t.tMessage)), tCallback(static_cast<KeptCallback_141082200&&>(t.tCallback)) {}
    ~Object_141082560();   // 0x0000000141082560
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_141082200 : FunctionImplBase, Object_141082560
{
    FunctionImpl_141082200(Object_141082560&& t) : Object_141082560(static_cast<Object_141082560&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014108BC50
    void Invoke() override;   // 0x0000000141089C90
    void GetTypeInfo() override;   // 0x0000000140BF0430
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141089C10
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141089C20
    void* GetCallable() override;   // 0x000000014005F0E0
};

// A callback that does nothing.
struct Nothing_141082200 {};
struct EmptyImpl_141082200 : FunctionImplBase, Nothing_141082200
{
    EmptyImpl_141082200(Nothing_141082200&& t) : Nothing_141082200(static_cast<Nothing_141082200&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
    void Invoke() override;   // 0x0000000140063C80
    void GetTypeInfo() override;   // 0x0000000140066BF0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014008A190
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014008A190
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Message_141D20718
{
    char aUnknown00[0x20];
    Message_00000001410F2100* second_;              // 0x20

    static Message_141D20718* default_instance_;   // 0x0000000141D20718

    const Message_00000001410F2100& second() const { return second_ != nullptr ? *second_ : *default_instance_->second_; }
};

struct Owner_141082060
{
    void ResetMessage();   // 0x0000000141082060
};

struct Owner_141082200
{
    void* pUnknown00;                               // 0x00
    JobQueue_141082200* pQueue;                     // 0x08

    void sub_0000000141082200(const Message_141D20718& tEvent);
};

// Clears the owner's own message, then queues a job for the event's account with a callback that does nothing.
// 0x0000000141082200
void Owner_141082200::sub_0000000141082200(const Message_141D20718& tEvent)
{
    ((Owner_141082060*)this)->ResetMessage();
    Function_14007FF80 tNothing((EmptyImpl_141082200*)nullptr, Nothing_141082200());
    Function_14007FF80 tJob((FunctionImpl_141082200*)nullptr, Object_141082560(this, tEvent.second(), static_cast<Function_14007FF80&&>(tNothing)));
    JobQueue_141082200* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
