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

// non-original: noalias on the functions that get the channel or a member of it; the link saw that they keep no address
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
    __declspec(noalias) void MergeFrom(const Message_0000000141118C70& from);   // 0x0000000141118C70
};

__declspec(noalias) void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Part_140BEC0B0 { virtual void* Destroy(unsigned int nFlags); };

// The message as this function holds it.
struct Channel_140BEC0B0
{
    void** pVtable;                             // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Part_140BEC0B0* f_18;                          // 0x18
    int f_20;                                   // 0x20
    int f_24;                                   // 0x24

    __forceinline Channel_140BEC0B0() : pVtable((void**)((char*)((const char*)g_00000001416E0F88))), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    static Channel_140BEC0B0* default_instance_;   // 0x0000000141D207F0

    __forceinline ~Channel_140BEC0B0();
    operator const Message_0000000141118C70&() const { return *(const Message_0000000141118C70*)this; }
    __forceinline void CopyFrom(const Message_0000000141118C70& tFrom)
    {
        if (&tFrom == (const Message_0000000141118C70*)this)
            return;
        ((void (*)(Channel_140BEC0B0*))pVtable[3])(this);
        ((Message_0000000141118C70*)this)->MergeFrom(tFrom);
    }
};
__forceinline Channel_140BEC0B0::~Channel_140BEC0B0()
{
    pVtable = (void**)((char*)((const char*)g_00000001416E0F88));
    if (this != default_instance_ && f_18)
        f_18->Destroy(1);
    sub_0000000140A02FE0(&internal_metadata);
}

struct Str_140BEC0B0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    __forceinline Str_140BEC0B0(const Str_140BEC0B0& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    __forceinline ~Str_140BEC0B0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Key_140BEC0B0
{
    int nId;                                        // 0x00
    Str_140BEC0B0 tName;                        // 0x08
};

// A string with a 16-byte buffer of its own; the top bit of the capacity says the storage is not owned.
struct Text_140BEC0B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    Text_140BEC0B0() : pData(aBuffer), nCapacity(0x800000000000000FULL) { nSize = 0; aBuffer[0] = 0; }
};
template <class T>
struct Optional_140BEC0B0
{
    union
    {
        char aValue[sizeof(T)];
        unsigned long long nAlign;
    };
    bool bHasValue;

    Optional_140BEC0B0() : bHasValue(false) {}
};
struct Timestamp_140127C40
{
    unsigned long long nNanoseconds;
    Timestamp_140127C40(unsigned long long n) : nNanoseconds(n) {}
};
Timestamp_140127C40 sub_0000000140127C40();   // 0x0000000140127C40
// The time it is made.
struct Now_140BEC0B0
{
    unsigned long long nNanoseconds;

    __forceinline Now_140BEC0B0() { ::new (this) Timestamp_140127C40(sub_0000000140127C40()); }   // non-original: made in place
};
struct Object_140B89DF0;
void sub_0000000140B89DF0(Object_140B89DF0* pThis);   // 0x0000000140B89DF0
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* assign(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0
// iblis: differs the length is passed in a struct of its own, which keeps its register

// The key as the event holds it; the event's destructor frees its text.
struct EventKey_140BEC0B0
{
    int nId;                                        // 0x00
    char* pName;                                    // 0x08
    unsigned long long aName[4];                    // 0x10

    __forceinline EventKey_140BEC0B0(const Key_140BEC0B0& t) : nId(t.nId) { sub_000000014005CDB0((String_1400357E0*)&pName, t.tName.pData, t.tName.nSize); }
};

// One queued event, stamped with the time it was made.
struct Event_140BEC0B0
{
    int nType;                                          // 0x00
    EventKey_140BEC0B0 tKey;                            // 0x08
    Optional_140BEC0B0<unsigned long long> tOptional38; // 0x38
    Optional_140BEC0B0<Text_140BEC0B0> tOptional48;   // 0x48
    Optional_140BEC0B0<unsigned long long> tOptional78; // 0x78
    Optional_140BEC0B0<Text_140BEC0B0> tOptional88;   // 0x88
    Text_140BEC0B0 tText;                             // 0xB8
    Now_140BEC0B0 tTime;                                // 0xE0
    bool bFlagE8;                                       // 0xE8
    bool bFlagE9;                                       // 0xE9

    __forceinline Event_140BEC0B0(int nType_, const Key_140BEC0B0& tKey_) : nType(nType_), tKey(tKey_), bFlagE8(false), bFlagE9(false) {}
    ~Event_140BEC0B0() { sub_0000000140B89DF0((Object_140B89DF0*)this); }
};
struct Settings_140B9F760;
struct Queue_140B9E170
{
    void Push(const Settings_140B9F760& tValue);   // 0x0000000140B9E170
};
struct Client_140BEC0B0
{
    char aUnknown000000[0x50BAA0];
    Queue_140B9E170 tEvents;                        // at +0x50BAA0
    char aUnknown50BAA1[0x5128B8 - 0x50BAA1];
    unsigned char nFlags;                           // at +0x5128B8

    __forceinline void Raise(const Event_140BEC0B0& tEvent)
    {
        if (!(nFlags & 1) || !(tEvent.nType == 7 || tEvent.nType == 8))
            tEvents.Push((const Settings_140B9F760&)tEvent);
    }
};
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

// The streams by key.
struct Node_140BEC0B0
{
    char aUnknown00[0x50];
    Message_0000000141118C70 tChannel;            // 0x50
};
struct Position_140BEC0B0
{
    Node_140BEC0B0* pNode;

    Position_140BEC0B0() {}
    Position_140BEC0B0(const Position_140BEC0B0& t) : pNode(t.pNode) {}
};
struct Streams_140BEC0B0
{
    char aUnknown00[8];

    __declspec(noalias) Position_140BEC0B0 sub_0000000140BEE6C0(const Key_140BEC0B0& tKey);   // 0x0000000140BEE6C0
};

struct Service_140BEC0B0;
// The services by type key.
struct ServiceNode_140BEC0B0
{
    ServiceNode_140BEC0B0* pNext;                   // 0x00
    unsigned long long nKey;                        // 0x08
    Service_140BEC0B0* pService;                      // 0x10
};
struct Services_140BEC0B0
{
    char aUnknown00[0x38];
    unsigned long long nBucketCount;                // 0x38
    ServiceNode_140BEC0B0** ppBuckets;              // 0x40

    static __forceinline unsigned long long HashKey(unsigned long long nKey)
    {
        nKey ^= nKey >> 33;
        nKey *= 0xFF51AFD7ED558CCDull;
        nKey ^= nKey >> 33;
        nKey *= 0xC4CEB9FE1A85EC53ull;
        nKey ^= nKey >> 33;
        return nKey;
    }
    __forceinline Service_140BEC0B0* Get(unsigned long long nKey) const
    {
        const ServiceNode_140BEC0B0* pNode = ppBuckets[HashKey(nKey) & (nBucketCount - 1)];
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

struct JobQueue_140BEC0B0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

// The callback as the job keeps it.
struct KeptCallback_140BEC0B0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140BEC0B0(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_140BEC0B0(KeptCallback_140BEC0B0&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_140BEC0B0() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: its owner, the owner's agent, the channel, the text and the callback handed over.
struct Object_141084030
{
    Service_140BEC0B0* pOwner;   // 0x00
    Message_00000001410F2100 tAgent;   // 0x08
    Message_0000000141118C70 tChannel;   // 0x30
    Str_140BEC0B0 tText;   // 0x58
    KeptCallback_140BEC0B0 tCallback;   // 0x80

    Object_141084030(Service_140BEC0B0* pOwner_, const Message_00000001410F2100& tAgent_, const Message_0000000141118C70& tChannel_, const Str_140BEC0B0& tText_, Function_14007FF80&& tCallback_)
        : pOwner(pOwner_), tAgent(tAgent_), tChannel(tChannel_), tText(tText_), tCallback(static_cast<Function_14007FF80&&>(tCallback_)) {}
    Object_141084030(Object_141084030&& t)
        : pOwner(t.pOwner), tAgent(static_cast<Message_00000001410F2100&&>(t.tAgent)), tChannel(static_cast<Message_0000000141118C70&&>(t.tChannel)), tText(static_cast<Str_140BEC0B0&&>(t.tText)), tCallback(static_cast<KeptCallback_140BEC0B0&&>(t.tCallback)) {}
    ~Object_141084030();   // 0x0000000141084030
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140BEC0B0
{
    void* pVtbl;                                    // 0x00
    unsigned long long aBound[0xA8 / 8];            // 0x08

    FunctionImpl_140BEC0B0(Object_141084030&& t);   // 0x000000014108B2A0
};

// What the callback keeps: the stream's key and the text.
struct Sent_140BEC0B0
{
    int nId;   // 0x00
    Str_140BEC0B0 tName;   // 0x08
    Str_140BEC0B0 tText;   // 0x30

    Sent_140BEC0B0(int nId_, const Str_140BEC0B0& tName_, const Str_140BEC0B0& tText_)
        : nId(nId_), tName(tName_), tText(tText_) {}
    Sent_140BEC0B0(Sent_140BEC0B0&& t)
        : nId(t.nId), tName(static_cast<Str_140BEC0B0&&>(t.tName)), tText(static_cast<Str_140BEC0B0&&>(t.tText)) {}
};

struct SentImpl_140BEC0B0 : FunctionImplBase, Sent_140BEC0B0
{
    SentImpl_140BEC0B0(Sent_140BEC0B0&& t) : Sent_140BEC0B0(static_cast<Sent_140BEC0B0&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140BF1100
    void Invoke() override;   // 0x0000000140BF0450
    void GetTypeInfo() override;   // 0x0000000140BF0430
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140BF03D0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140BF03D0
    void* GetCallable() override;   // 0x000000014005F0E0
};

static __forceinline Function_14007FF80 Wrap_140BEC0B0(Sent_140BEC0B0 tKept)
{
    return Function_14007FF80((SentImpl_140BEC0B0*)nullptr, static_cast<Sent_140BEC0B0&&>(tKept));
}
static __forceinline Function_14007FF80 OnSent_140BEC0B0(const Key_140BEC0B0& tKey, const Str_140BEC0B0& tText)
{
    return Wrap_140BEC0B0(Sent_140BEC0B0(tKey.nId, tKey.tName, tText));
}
struct Service_140BEC0B0
{
    void* pUnknown00;                               // 0x00
    JobQueue_140BEC0B0* pQueue;                     // 0x08
    char aUnknown10[0x40 - 0x10];
    Message_00000001410F2100 tAgent;              // 0x40

    __forceinline void Post(const Message_0000000141118C70& tChannel, const Str_140BEC0B0& tText, Function_14007FF80&& tCallback)
    {
        Function_14007FF80 tJob((FunctionImpl_140BEC0B0*)nullptr, Object_141084030(this, tAgent, tChannel, tText, static_cast<Function_14007FF80&&>(tCallback)));
        JobQueue_140BEC0B0* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

struct Owner_140BEC0B0
{
    Services_140BEC0B0* pServices;              // 0x00
    Streams_140BEC0B0 tStreams;                 // 0x08

    void sub_0000000140BEC0B0(const Key_140BEC0B0& tKey, const Str_140BEC0B0& tText);
};

// Sends the text on the channel of the stream with the given key: queues a job that holds the channel, the text and a
// callback with both. Without such a channel it raises event 11 with the text instead.
// 0x0000000140BEC0B0
void Owner_140BEC0B0::sub_0000000140BEC0B0(const Key_140BEC0B0& tKey, const Str_140BEC0B0& tText)
{
    bool bSent = false;
    if (pServices != nullptr)
    {
        Service_140BEC0B0* pService = pServices->Get(g_00000001418AF508);
        Channel_140BEC0B0 tChannel;
        Position_140BEC0B0 tFound = tStreams.sub_0000000140BEE6C0(tKey);
        if (tFound.pNode != (Node_140BEC0B0*)&tStreams)
        {
            tChannel.CopyFrom(tFound.pNode->tChannel);
            bSent = true;
            pService->Post(tChannel, tText, OnSent_140BEC0B0(tKey, tText));
        }
    }
    if (!bSent)
    {
        Client_140BEC0B0* pClient = (Client_140BEC0B0*)sub_0000000140B8B7B0();
        Event_140BEC0B0 tEvent(11, tKey);
        assign((String_1400357E0*)&tEvent.tText, tText.pData, Param2_1400648B0{ tText.nSize });
        pClient->Raise(tEvent);
    }
}
