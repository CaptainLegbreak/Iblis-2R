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
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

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

extern void* g_00000001416E0F88[];   // 0x00000001416E0F88

struct Message_0000000141118C70
{
    void** pVtable;                             // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    int f_20;                                   // 0x20
    int f_24;                                   // 0x24

    __forceinline Message_0000000141118C70(const Message_0000000141118C70& tOther) : pVtable((void**)((char*)((const char*)g_00000001416E0F88))), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_0000000141118C70& from);   // 0x0000000141118C70
};

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Part_140BEBD20 { virtual void* Destroy(unsigned int nFlags); };

// The message as this function holds it.
struct Channel_140BEBD20
{
    void** pVtable;                             // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Part_140BEBD20* f_18;                          // 0x18
    int f_20;                                   // 0x20
    int f_24;                                   // 0x24

    __forceinline Channel_140BEBD20() : pVtable((void**)((char*)((const char*)g_00000001416E0F88))), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    static Channel_140BEBD20* default_instance_;   // 0x0000000141D207F0

    __forceinline ~Channel_140BEBD20();
    operator const Message_0000000141118C70&() const { return *(const Message_0000000141118C70*)this; }
    __forceinline bool CopyFrom(const Message_0000000141118C70& tFrom)
    {
        if (&tFrom == (const Message_0000000141118C70*)this)
            return false;
        ((void (*)(Channel_140BEBD20*))pVtable[3])(this);
        ((Message_0000000141118C70*)this)->MergeFrom(tFrom);
        return true;
    }
};
__forceinline Channel_140BEBD20::~Channel_140BEBD20()
{
    pVtable = (void**)((char*)((const char*)g_00000001416E0F88));
    if (this != default_instance_ && f_18)
        f_18->Destroy(1);
    sub_0000000140A02FE0(&internal_metadata);
}

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Str_140BEBD20
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    __forceinline Str_140BEBD20(const Str_140BEBD20& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    __forceinline ~Str_140BEBD20()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Key_140BEBD20
{
    int nId;                                        // 0x00
    Str_140BEBD20 tName;                        // 0x08
};

// The streams by key.
struct Node_140BEBD20
{
    char aUnknown00[0x50];
    Message_0000000141118C70 tChannel;            // 0x50
};
struct Position_140BEBD20
{
    Node_140BEBD20* pNode;

    Position_140BEBD20() {}
    Position_140BEBD20(const Position_140BEBD20& t) : pNode(t.pNode) {}
};
struct Streams_140BEBD20
{
    char aUnknown00[8];

    __declspec(noalias) Position_140BEBD20 sub_0000000140BEE6C0(const Key_140BEBD20& tKey);   // 0x0000000140BEE6C0
};

struct Service_140BEBD20;
// The services by type key.
struct ServiceNode_140BEBD20
{
    ServiceNode_140BEBD20* pNext;                   // 0x00
    unsigned long long nKey;                        // 0x08
    Service_140BEBD20* pService;                      // 0x10
};
struct Services_140BEBD20
{
    char aUnknown00[0x38];
    unsigned long long nBucketCount;                // 0x38
    ServiceNode_140BEBD20** ppBuckets;              // 0x40

    static __forceinline unsigned long long HashKey(unsigned long long nKey)
    {
        nKey ^= nKey >> 33;
        nKey *= 0xFF51AFD7ED558CCDull;
        nKey ^= nKey >> 33;
        nKey *= 0xC4CEB9FE1A85EC53ull;
        nKey ^= nKey >> 33;
        return nKey;
    }
    __forceinline Service_140BEBD20* Get(unsigned long long nKey) const
    {
        const ServiceNode_140BEBD20* pNode = ppBuckets[HashKey(nKey) & (nBucketCount - 1)];
        while (pNode)
        {
            if (nKey == pNode->nKey)
                return pNode->pService;
            pNode = pNode->pNext;
        }
        __assume(0);
    }
};
extern unsigned long long g_00000001418AF508;   // 0x00000001418AF508

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_140BEBD20
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

// The callback as the job keeps it.
struct KeptCallback_140BEBD20
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140BEBD20(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_140BEBD20(KeptCallback_140BEBD20&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_140BEBD20() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: its owner, the owner's agent, the channel and the callback handed over.
struct Object_141082FA0
{
    Service_140BEBD20* pOwner;   // 0x00
    Message_00000001410F2100 tAgent;   // 0x08
    Message_0000000141118C70 tChannel;   // 0x30
    KeptCallback_140BEBD20 tCallback;   // 0x58

    Object_141082FA0(Service_140BEBD20* pOwner_, const Message_00000001410F2100& tAgent_, const Message_0000000141118C70& tChannel_, Function_14007FF80&& tCallback_)
        : pOwner(pOwner_), tAgent(tAgent_), tChannel(tChannel_), tCallback(static_cast<Function_14007FF80&&>(tCallback_)) {}
    Object_141082FA0(Object_141082FA0&& t)
        : pOwner(t.pOwner), tAgent(static_cast<Message_00000001410F2100&&>(t.tAgent)), tChannel(static_cast<Message_0000000141118C70&&>(t.tChannel)), tCallback(static_cast<KeptCallback_140BEBD20&&>(t.tCallback)) {}
    ~Object_141082FA0();   // 0x0000000141082FA0
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140BEBD20
{
    void* pVtbl;                                    // 0x00
    unsigned long long aBound[0x80 / 8];            // 0x08

    FunctionImpl_140BEBD20(Object_141082FA0&& t);   // 0x000000014108B0E0
};

// What the callback keeps: the stream's key and the flag.
struct Left_140BEBD20
{
    int nId;   // 0x00
    Str_140BEBD20 tName;   // 0x08
    bool bFlag;   // 0x30

    Left_140BEBD20(int nId_, const Str_140BEBD20& tName_, bool bFlag_)
        : nId(nId_), tName(tName_), bFlag(bFlag_) {}
    Left_140BEBD20(Left_140BEBD20&& t)
        : nId(t.nId), tName(static_cast<Str_140BEBD20&&>(t.tName)), bFlag(t.bFlag) {}
};

struct LeftImpl_140BEBD20 : FunctionImplBase, Left_140BEBD20
{
    LeftImpl_140BEBD20(Left_140BEBD20&& t) : Left_140BEBD20(static_cast<Left_140BEBD20&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140489730
    void Invoke() override;   // 0x0000000140BF05C0
    void GetTypeInfo() override;   // 0x000000014007E920
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140BF0570
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140BF0570
    void* GetCallable() override;   // 0x000000014005F0E0
};

static __forceinline Function_14007FF80 OnLeft_140BEBD20(const Key_140BEBD20& tKey, bool bFlag)
{
    Left_140BEBD20 tKept(tKey.nId, tKey.tName, bFlag);
    return Function_14007FF80((LeftImpl_140BEBD20*)nullptr, static_cast<Left_140BEBD20&&>(tKept));
}
struct Service_140BEBD20
{
    void* pUnknown00;                               // 0x00
    JobQueue_140BEBD20* pQueue;                     // 0x08
    char aUnknown10[0x40 - 0x10];
    Message_00000001410F2100 tAgent;              // 0x40

    __forceinline void Post(const Message_0000000141118C70& tChannel, Function_14007FF80&& tCallback)
    {
        Function_14007FF80 tJob((FunctionImpl_140BEBD20*)nullptr, Object_141082FA0(this, tAgent, tChannel, static_cast<Function_14007FF80&&>(tCallback)));
        JobQueue_140BEBD20* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

struct Owner_140BEBD20
{
    Services_140BEBD20* pServices;              // 0x00
    Streams_140BEBD20 tStreams;                 // 0x08

    void sub_0000000140BEBD20(const Key_140BEBD20& tKey, bool bFlag);
};

// Leaves the channel of the stream with the given key: queues a job that holds the channel and a callback with the key.
// 0x0000000140BEBD20
void Owner_140BEBD20::sub_0000000140BEBD20(const Key_140BEBD20& tKey, bool bFlag)
{
    Services_140BEBD20* pServices = this->pServices;
    if (pServices == nullptr)
        return;
    Channel_140BEBD20 tChannel;
    Position_140BEBD20 tFound = tStreams.sub_0000000140BEE6C0(tKey);
    if (tFound.pNode != (Node_140BEBD20*)&tStreams)
    {
        // non-original: read again only after the copy, as the original does
        if (tChannel.CopyFrom(tFound.pNode->tChannel))
            pServices = this->pServices;
        Service_140BEBD20* pService = pServices->Get(g_00000001418AF508);
        pService->Post(tChannel, OnLeft_140BEBD20(tKey, bFlag));
    }
    else
        sub_0000000140B57020("BGSChannelService", 4, "<>", 0, "Cannot leave a non-channel stream");
}
