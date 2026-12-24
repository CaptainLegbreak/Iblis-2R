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
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8

struct Message_00000001410F1350
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18
    int f_1C;                                       // 0x1C

    __forceinline Message_00000001410F1350(const Message_00000001410F1350& from) : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct Message_00000001410F3650
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    Message_00000001410F1350* f_18;                 // 0x18
    void* f_20;                                     // 0x20

    static Message_00000001410F3650* default_instance_;   // 0x0000000141D20718

    const Message_00000001410F1350& first() const { return f_18 != nullptr ? *f_18 : *default_instance_->f_18; }
    void MergeFrom(const Message_00000001410F3650& from);   // 0x00000001410F3650
    void CopyFrom(const Message_00000001410F3650& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};

struct Queue_140B94560;

// The services by type key.
struct ServiceNode_140B94560
{
    ServiceNode_140B94560* pNext;                   // 0x00
    unsigned long long nKey;                        // 0x08
    Queue_140B94560* pService;                      // 0x10
};
struct Services_140B94560
{
    char aUnknown00[0x38];
    unsigned long long nBucketCount;                // 0x38
    ServiceNode_140B94560** ppBuckets;              // 0x40

    static __forceinline unsigned long long HashKey(unsigned long long h)
    {
        h ^= h >> 33;
        h *= 0xFF51AFD7ED558CCDull;
        h ^= h >> 33;
        h *= 0xC4CEB9FE1A85EC53ull;
        h ^= h >> 33;
        return h;
    }
    __forceinline Queue_140B94560* Get(unsigned long long nKey) const
    {
        const ServiceNode_140B94560* pNode = ppBuckets[HashKey(nKey) & (nBucketCount - 1)];
        while (pNode)
        {
            if (nKey == pNode->nKey)
                return pNode->pService;
            pNode = pNode->pNext;
        }
        __assume(0);
    }
};
extern unsigned long long g_00000001418ABE18;   // 0x00000001418ABE18

struct Owner_140B94560;
void sub_0000000140BD8760(Owner_140B94560* pOwner);   // 0x0000000140BD8760
void sub_0000000140BDBAC0(void* pMember);   // 0x0000000140BDBAC0

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_140B94560
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

// The callback as the job keeps it.
struct KeptCallback_140B94560
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140B94560(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_140B94560(KeptCallback_140B94560&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_140B94560() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: its owner, a copy of the message and the callback handed over.
struct Object_141064450
{
    Queue_140B94560* pQueueOwner;   // 0x00
    Message_00000001410F1350 tMessage;   // 0x08
    KeptCallback_140B94560 tCallback;   // 0x28

    Object_141064450(Queue_140B94560* pQueueOwner_, const Message_00000001410F1350& tMessage_, Function_14007FF80&& tCallback_)
        : pQueueOwner(pQueueOwner_), tMessage(tMessage_), tCallback(static_cast<Function_14007FF80&&>(tCallback_)) {}
    Object_141064450(Object_141064450&& t)
        : pQueueOwner(t.pQueueOwner), tMessage(static_cast<Message_00000001410F1350&&>(t.tMessage)), tCallback(static_cast<KeptCallback_140B94560&&>(t.tCallback)) {}
    ~Object_141064450();   // 0x0000000141064450
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140B94560 : FunctionImplBase, Object_141064450
{
    FunctionImpl_140B94560(Object_141064450&& t) : Object_141064450(static_cast<Object_141064450&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141064CA0
    void Invoke() override;   // 0x0000000141064B50
    void GetTypeInfo() override;   // 0x0000000140B95940
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141064AD0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141064AE0
    void* GetCallable() override;   // 0x000000014005F0E0
};

// The callback handed over: it only holds the owner.
struct Notify_140B94560
{
    Owner_140B94560* pOwner;                        // 0x00
};
struct NotifyImpl_140B94560 : FunctionImplBase, Notify_140B94560
{
    NotifyImpl_140B94560(Notify_140B94560&& t) : Notify_140B94560(static_cast<Notify_140B94560&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
    void Invoke() override;   // 0x0000000140B95AF0
    void GetTypeInfo() override;   // 0x0000000140066F60
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140B95AD0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140B95AD0
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Queue_140B94560
{
    void* pUnknown00;                               // 0x00
    JobQueue_140B94560* pQueue;                     // 0x08

    __forceinline void Post(const Message_00000001410F1350& tMessage, Function_14007FF80&& tCallback)
    {
        Function_14007FF80 tJob((FunctionImpl_140B94560*)nullptr, Object_141064450(this, tMessage, static_cast<Function_14007FF80&&>(tCallback)));
        JobQueue_140B94560* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

struct Owner_140B94560
{
    char aUnknown0000[0x30];
    char tMember[0x2848];                           // 0x0030
    Services_140B94560* pServices;                  // 0x2878
    Message_00000001410F3650 tCurrent;              // 0x2880

    void sub_0000000140B94560(void* pUnused, const Message_00000001410F3650& tMessage);
};

// Takes over the message, resets what hangs on the old one, then queues a job for the message's first part with a
// callback to this object.
// 0x0000000140B94560
void Owner_140B94560::sub_0000000140B94560(void* pUnused, const Message_00000001410F3650& tMessage)
{
    tCurrent.CopyFrom(tMessage);
    sub_0000000140BD8760(this);
    sub_0000000140BDBAC0(tMember);
    Queue_140B94560* pService = pServices->Get(g_00000001418ABE18);
    pService->Post(tMessage.first(), Function_14007FF80((NotifyImpl_140B94560*)nullptr, Notify_140B94560{ this }));
}
