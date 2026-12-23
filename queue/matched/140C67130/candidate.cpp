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

extern void* g_00000001417CE390[];   // 0x00000001417CE390

struct Message_000000014119D330
{
    void** pVtable;                             // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    int f_20;                                   // 0x20
    int f_24;                                   // 0x24

    __forceinline Message_000000014119D330(const Message_000000014119D330& tOther) : pVtable((void**)((char*)((const char*)g_00000001417CE390))), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330
};

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Part_140C67130 { virtual void* Destroy(unsigned int nFlags); };

// The message as this function holds it.
struct Channel_140C67130
{
    void** pVtable;                             // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Part_140C67130* f_18;                          // 0x18
    int f_20;                                   // 0x20
    int f_24;                                   // 0x24

    __forceinline Channel_140C67130() : pVtable((void**)((char*)((const char*)g_00000001417CE390))), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    static Channel_140C67130* default_instance_;   // 0x0000000141E0F9B8

    __forceinline ~Channel_140C67130();
    operator const Message_000000014119D330&() const { return *(const Message_000000014119D330*)this; }
    __forceinline bool CopyFrom(const Message_000000014119D330& tFrom)
    {
        if (&tFrom == (const Message_000000014119D330*)this)
            return false;
        ((void (*)(Channel_140C67130*))pVtable[3])(this);
        ((Message_000000014119D330*)this)->MergeFrom(tFrom);
        return true;
    }
};
__forceinline Channel_140C67130::~Channel_140C67130()
{
    pVtable = (void**)((char*)((const char*)g_00000001417CE390));
    if (this != default_instance_ && f_18)
        f_18->Destroy(1);
    sub_0000000140A7CCF0(&internal_metadata);
}

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Str_140C67130
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    __forceinline Str_140C67130(const Str_140C67130& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    __forceinline ~Str_140C67130()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Key_140C67130
{
    int nId;                                        // 0x00
    Str_140C67130 tName;                        // 0x08
};

// The streams by key.
struct Node_140C67130
{
    char aUnknown00[0x50];
    Message_000000014119D330 tChannel;            // 0x50
};
struct Position_140C67130
{
    Node_140C67130* pNode;

    Position_140C67130() {}
    Position_140C67130(const Position_140C67130& t) : pNode(t.pNode) {}
};
struct Streams_140C67130
{
    char aUnknown00[8];

    __declspec(noalias) Position_140C67130 sub_0000000140C69B10(const Key_140C67130& tKey);   // 0x0000000140C69B10
};

struct Service_140C67130;
// The services by type key.
struct ServiceNode_140C67130
{
    ServiceNode_140C67130* pNext;                   // 0x00
    unsigned long long nKey;                        // 0x08
    Service_140C67130* pService;                      // 0x10
};
struct Services_140C67130
{
    char aUnknown00[0x38];
    unsigned long long nBucketCount;                // 0x38
    ServiceNode_140C67130** ppBuckets;              // 0x40

    static __forceinline unsigned long long HashKey(unsigned long long nKey)
    {
        nKey ^= nKey >> 33;
        nKey *= 0xFF51AFD7ED558CCDull;
        nKey ^= nKey >> 33;
        nKey *= 0xC4CEB9FE1A85EC53ull;
        nKey ^= nKey >> 33;
        return nKey;
    }
    __forceinline Service_140C67130* Get(unsigned long long nKey) const
    {
        const ServiceNode_140C67130* pNode = ppBuckets[HashKey(nKey) & (nBucketCount - 1)];
        while (pNode)
        {
            if (nKey == pNode->nKey)
                return pNode->pService;
            pNode = pNode->pNext;
        }
        __assume(0);
    }
};
extern unsigned long long g_000000014199E358;   // 0x000000014199E358

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_140C67130
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

// The callback as the job keeps it.
struct KeptCallback_140C67130
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140C67130(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_140C67130(KeptCallback_140C67130&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_140C67130() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// What the job keeps: its owner, the owner's agent, the channel and the callback handed over.
struct Object_141107360
{
    Service_140C67130* pOwner;   // 0x00
    Message_00000001411765B0 tAgent;   // 0x08
    Message_000000014119D330 tChannel;   // 0x30
    KeptCallback_140C67130 tCallback;   // 0x58

    Object_141107360(Service_140C67130* pOwner_, const Message_00000001411765B0& tAgent_, const Message_000000014119D330& tChannel_, Function_14008F8C0&& tCallback_)
        : pOwner(pOwner_), tAgent(tAgent_), tChannel(tChannel_), tCallback(static_cast<Function_14008F8C0&&>(tCallback_)) {}
    Object_141107360(Object_141107360&& t)
        : pOwner(t.pOwner), tAgent(static_cast<Message_00000001411765B0&&>(t.tAgent)), tChannel(static_cast<Message_000000014119D330&&>(t.tChannel)), tCallback(static_cast<KeptCallback_140C67130&&>(t.tCallback)) {}
    ~Object_141107360();   // 0x0000000141107360
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140C67130
{
    void* pVtbl;                                    // 0x00
    unsigned long long aBound[0x80 / 8];            // 0x08

    FunctionImpl_140C67130(Object_141107360&& t);   // 0x000000014110F4C0
};

// What the callback keeps: the stream's key and the flag.
struct Left_140C67130
{
    int nId;   // 0x00
    Str_140C67130 tName;   // 0x08
    bool bFlag;   // 0x30

    Left_140C67130(int nId_, const Str_140C67130& tName_, bool bFlag_)
        : nId(nId_), tName(tName_), bFlag(bFlag_) {}
    Left_140C67130(Left_140C67130&& t)
        : nId(t.nId), tName(static_cast<Str_140C67130&&>(t.tName)), bFlag(t.bFlag) {}
};

struct LeftImpl_140C67130 : FunctionImplBase, Left_140C67130
{
    LeftImpl_140C67130(Left_140C67130&& t) : Left_140C67130(static_cast<Left_140C67130&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001404D5E80
    void Invoke() override;   // 0x0000000140C6BA10
    void GetTypeInfo() override;   // 0x000000014008E3A0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C6B9C0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C6B9C0
    void* GetCallable() override;   // 0x000000014005F300
};

static __forceinline Function_14008F8C0 OnLeft_140C67130(const Key_140C67130& tKey, bool bFlag)
{
    Left_140C67130 tKept(tKey.nId, tKey.tName, bFlag);
    return Function_14008F8C0((LeftImpl_140C67130*)nullptr, static_cast<Left_140C67130&&>(tKept));
}
struct Service_140C67130
{
    void* pUnknown00;                               // 0x00
    JobQueue_140C67130* pQueue;                     // 0x08
    char aUnknown10[0x40 - 0x10];
    Message_00000001411765B0 tAgent;              // 0x40

    __forceinline void Post(const Message_000000014119D330& tChannel, Function_14008F8C0&& tCallback)
    {
        Function_14008F8C0 tJob((FunctionImpl_140C67130*)nullptr, Object_141107360(this, tAgent, tChannel, static_cast<Function_14008F8C0&&>(tCallback)));
        JobQueue_140C67130* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

struct Owner_140C67130
{
    Services_140C67130* pServices;              // 0x00
    Streams_140C67130 tStreams;                 // 0x08

    void sub_0000000140C67130(const Key_140C67130& tKey, bool bFlag);
};

// Leaves the channel of the stream with the given key: queues a job that holds the channel and a callback with the key.
// 0x0000000140C67130
void Owner_140C67130::sub_0000000140C67130(const Key_140C67130& tKey, bool bFlag)
{
    Services_140C67130* pServices = this->pServices;
    if (pServices == nullptr)
        return;
    Channel_140C67130 tChannel;
    Position_140C67130 tFound = tStreams.sub_0000000140C69B10(tKey);
    if (tFound.pNode != (Node_140C67130*)&tStreams)
    {
        // non-original: read again only after the copy, as the original does
        if (tChannel.CopyFrom(tFound.pNode->tChannel))
            pServices = this->pServices;
        Service_140C67130* pService = pServices->Get(g_000000014199E358);
        pService->Post(tChannel, OnLeft_140C67130(tKey, bFlag));
    }
    else
        sub_0000000140BD1C10("BGSChannelService", 4, "<>", 0, "Cannot leave a non-channel stream");
}
