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
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

struct Message_0000000141175800
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18
    int f_1C;                                       // 0x1C

    __forceinline Message_0000000141175800(const Message_0000000141175800& from) : pVtbl(g_00000001417CBD98), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct Message_0000000141177B00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    Message_0000000141175800* f_18;                 // 0x18
    void* f_20;                                     // 0x20

    static Message_0000000141177B00* default_instance_;   // 0x0000000141E0F938

    const Message_0000000141175800& first() const { return f_18 != nullptr ? *f_18 : *default_instance_->f_18; }
    void MergeFrom(const Message_0000000141177B00& from);   // 0x0000000141177B00
    void CopyFrom(const Message_0000000141177B00& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};

struct Queue_140C0F220;

// The services by type key.
struct ServiceNode_140C0F220
{
    ServiceNode_140C0F220* pNext;                   // 0x00
    unsigned long long nKey;                        // 0x08
    Queue_140C0F220* pService;                      // 0x10
};
struct Services_140C0F220
{
    char aUnknown00[0x38];
    unsigned long long nBucketCount;                // 0x38
    ServiceNode_140C0F220** ppBuckets;              // 0x40

    static __forceinline unsigned long long HashKey(unsigned long long h)
    {
        h ^= h >> 33;
        h *= 0xFF51AFD7ED558CCDull;
        h ^= h >> 33;
        h *= 0xC4CEB9FE1A85EC53ull;
        h ^= h >> 33;
        return h;
    }
    __forceinline Queue_140C0F220* Get(unsigned long long nKey) const
    {
        const ServiceNode_140C0F220* pNode = ppBuckets[HashKey(nKey) & (nBucketCount - 1)];
        while (pNode)
        {
            if (nKey == pNode->nKey)
                return pNode->pService;
            pNode = pNode->pNext;
        }
        __assume(0);
    }
};
extern unsigned long long g_000000014199ABB8;   // 0x000000014199ABB8

struct Owner_140C0F220;
void sub_0000000140C53B60(Owner_140C0F220* pOwner);   // 0x0000000140C53B60
void sub_0000000140C56EC0(void* pMember);   // 0x0000000140C56EC0

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_140C0F220
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

// The callback as the job keeps it.
struct KeptCallback_140C0F220
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140C0F220(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_140C0F220(KeptCallback_140C0F220&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_140C0F220() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// What the job keeps: its owner, a copy of the message and the callback handed over.
struct Object_1410E8720
{
    Queue_140C0F220* pQueueOwner;   // 0x00
    Message_0000000141175800 tMessage;   // 0x08
    KeptCallback_140C0F220 tCallback;   // 0x28

    Object_1410E8720(Queue_140C0F220* pQueueOwner_, const Message_0000000141175800& tMessage_, Function_14008F8C0&& tCallback_)
        : pQueueOwner(pQueueOwner_), tMessage(tMessage_), tCallback(static_cast<Function_14008F8C0&&>(tCallback_)) {}
    Object_1410E8720(Object_1410E8720&& t)
        : pQueueOwner(t.pQueueOwner), tMessage(static_cast<Message_0000000141175800&&>(t.tMessage)), tCallback(static_cast<KeptCallback_140C0F220&&>(t.tCallback)) {}
    ~Object_1410E8720();   // 0x00000001410E8720
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140C0F220 : FunctionImplBase, Object_1410E8720
{
    FunctionImpl_140C0F220(Object_1410E8720&& t) : Object_1410E8720(static_cast<Object_1410E8720&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001410E8F70
    void Invoke() override;   // 0x00000001410E8E20
    void GetTypeInfo() override;   // 0x0000000140C10600
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410E8DA0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410E8DB0
    void* GetCallable() override;   // 0x000000014005F300
};

// The callback handed over: it only holds the owner.
struct Notify_140C0F220
{
    Owner_140C0F220* pOwner;                        // 0x00
};
struct NotifyImpl_140C0F220 : FunctionImplBase, Notify_140C0F220
{
    NotifyImpl_140C0F220(Notify_140C0F220&& t) : Notify_140C0F220(static_cast<Notify_140C0F220&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
    void Invoke() override;   // 0x0000000140C107B0
    void GetTypeInfo() override;   // 0x000000014006C750
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C10790
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C10790
    void* GetCallable() override;   // 0x000000014005F300
};

struct Queue_140C0F220
{
    void* pUnknown00;                               // 0x00
    JobQueue_140C0F220* pQueue;                     // 0x08

    __forceinline void Post(const Message_0000000141175800& tMessage, Function_14008F8C0&& tCallback)
    {
        Function_14008F8C0 tJob((FunctionImpl_140C0F220*)nullptr, Object_1410E8720(this, tMessage, static_cast<Function_14008F8C0&&>(tCallback)));
        JobQueue_140C0F220* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

struct Owner_140C0F220
{
    char aUnknown0000[0x30];
    char tMember[0x2AC8];                           // 0x0030
    Services_140C0F220* pServices;                  // 0x2AF8
    Message_0000000141177B00 tCurrent;              // 0x2B00

    void sub_0000000140C0F220(void* pUnused, const Message_0000000141177B00& tMessage);
};

// Takes over the message, resets what hangs on the old one, then queues a job for the message's first part with a
// callback to this object.
// 0x0000000140C0F220
void Owner_140C0F220::sub_0000000140C0F220(void* pUnused, const Message_0000000141177B00& tMessage)
{
    tCurrent.CopyFrom(tMessage);
    sub_0000000140C53B60(this);
    sub_0000000140C56EC0(tMember);
    Queue_140C0F220* pService = pServices->Get(g_000000014199ABB8);
    pService->Post(tMessage.first(), Function_14008F8C0((NotifyImpl_140C0F220*)nullptr, Notify_140C0F220{ this }));
}
