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

// non-original: noalias on the functions that get the channel or a member of it; the link saw that they keep no address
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
    __declspec(noalias) void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330
};

__declspec(noalias) void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Part_140C674C0 { virtual void* Destroy(unsigned int nFlags); };

// The message as this function holds it.
struct Channel_140C674C0
{
    void** pVtable;                             // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Part_140C674C0* f_18;                          // 0x18
    int f_20;                                   // 0x20
    int f_24;                                   // 0x24

    __forceinline Channel_140C674C0() : pVtable((void**)((char*)((const char*)g_00000001417CE390))), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    static Channel_140C674C0* default_instance_;   // 0x0000000141E0F9B8

    __forceinline ~Channel_140C674C0();
    operator const Message_000000014119D330&() const { return *(const Message_000000014119D330*)this; }
    __forceinline void CopyFrom(const Message_000000014119D330& tFrom)
    {
        if (&tFrom == (const Message_000000014119D330*)this)
            return;
        ((void (*)(Channel_140C674C0*))pVtable[3])(this);
        ((Message_000000014119D330*)this)->MergeFrom(tFrom);
    }
};
__forceinline Channel_140C674C0::~Channel_140C674C0()
{
    pVtable = (void**)((char*)((const char*)g_00000001417CE390));
    if (this != default_instance_ && f_18)
        f_18->Destroy(1);
    sub_0000000140A7CCF0(&internal_metadata);
}

struct Str_140C674C0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    __forceinline Str_140C674C0(const Str_140C674C0& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    __forceinline ~Str_140C674C0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Key_140C674C0
{
    int nId;                                        // 0x00
    Str_140C674C0 tName;                        // 0x08
};

// A string with a 16-byte buffer of its own; the top bit of the capacity says the storage is not owned.
struct Text_140C674C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    Text_140C674C0() : pData(aBuffer), nCapacity(0x800000000000000FULL) { nSize = 0; aBuffer[0] = 0; }
};
template <class T>
struct Optional_140C674C0
{
    union
    {
        char aValue[sizeof(T)];
        unsigned long long nAlign;
    };
    bool bHasValue;

    Optional_140C674C0() : bHasValue(false) {}
};
struct Timestamp_140152CC0
{
    unsigned long long nNanoseconds;
    Timestamp_140152CC0(unsigned long long n) : nNanoseconds(n) {}
};
Timestamp_140152CC0 sub_0000000140152CC0();   // 0x0000000140152CC0
// The time it is made.
struct Now_140C674C0
{
    unsigned long long nNanoseconds;

    __forceinline Now_140C674C0() { ::new (this) Timestamp_140152CC0(sub_0000000140152CC0()); }   // non-original: made in place
};
struct Object_140C04870;
void sub_0000000140C04870(Object_140C04870* pThis);   // 0x0000000140C04870
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

// The key as the event holds it; the event's destructor frees its text.
struct EventKey_140C674C0
{
    int nId;                                        // 0x00
    char* pName;                                    // 0x08
    unsigned long long aName[4];                    // 0x10

    __forceinline EventKey_140C674C0(const Key_140C674C0& t) : nId(t.nId) { sub_000000014005CDA0((String_140035890*)&pName, t.tName.pData, t.tName.nSize); }
};

// One queued event, stamped with the time it was made.
struct Event_140C674C0
{
    int nType;                                          // 0x00
    EventKey_140C674C0 tKey;                            // 0x08
    Optional_140C674C0<unsigned long long> tOptional38; // 0x38
    Optional_140C674C0<Text_140C674C0> tOptional48;   // 0x48
    Optional_140C674C0<unsigned long long> tOptional78; // 0x78
    Optional_140C674C0<Text_140C674C0> tOptional88;   // 0x88
    Text_140C674C0 tText;                             // 0xB8
    Now_140C674C0 tTime;                                // 0xE0
    bool bFlagE8;                                       // 0xE8
    bool bFlagE9;                                       // 0xE9

    __forceinline Event_140C674C0(int nType_, const Key_140C674C0& tKey_) : nType(nType_), tKey(tKey_), bFlagE8(false), bFlagE9(false) {}
    ~Event_140C674C0() { sub_0000000140C04870((Object_140C04870*)this); }
};
struct Settings_140C1A430;
struct Queue_140C18E40
{
    void Push(const Settings_140C1A430& tValue);   // 0x0000000140C18E40
};
struct Client_140C674C0
{
    char aUnknown000000[0x50BD50];
    Queue_140C18E40 tEvents;                        // at +0x50BD50
    char aUnknown50BD51[0x512B68 - 0x50BD51];
    unsigned char nFlags;                           // at +0x512B68

    __forceinline void Raise(const Event_140C674C0& tEvent)
    {
        if (!(nFlags & 1) || !(tEvent.nType == 7 || tEvent.nType == 8))
            tEvents.Push((const Settings_140C1A430&)tEvent);
    }
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// The streams by key.
struct Node_140C674C0
{
    char aUnknown00[0x50];
    Message_000000014119D330 tChannel;            // 0x50
};
struct Position_140C674C0
{
    Node_140C674C0* pNode;

    Position_140C674C0() {}
    Position_140C674C0(const Position_140C674C0& t) : pNode(t.pNode) {}
};
struct Streams_140C674C0
{
    char aUnknown00[8];

    __declspec(noalias) Position_140C674C0 sub_0000000140C69B10(const Key_140C674C0& tKey);   // 0x0000000140C69B10
};

struct Service_140C674C0;
// The services by type key.
struct ServiceNode_140C674C0
{
    ServiceNode_140C674C0* pNext;                   // 0x00
    unsigned long long nKey;                        // 0x08
    Service_140C674C0* pService;                      // 0x10
};
struct Services_140C674C0
{
    char aUnknown00[0x38];
    unsigned long long nBucketCount;                // 0x38
    ServiceNode_140C674C0** ppBuckets;              // 0x40

    static __forceinline unsigned long long HashKey(unsigned long long nKey)
    {
        nKey ^= nKey >> 33;
        nKey *= 0xFF51AFD7ED558CCDull;
        nKey ^= nKey >> 33;
        nKey *= 0xC4CEB9FE1A85EC53ull;
        nKey ^= nKey >> 33;
        return nKey;
    }
    __forceinline Service_140C674C0* Get(unsigned long long nKey) const
    {
        const ServiceNode_140C674C0* pNode = ppBuckets[HashKey(nKey) & (nBucketCount - 1)];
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

struct JobQueue_140C674C0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

// The callback as the job keeps it.
struct KeptCallback_140C674C0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140C674C0(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_140C674C0(KeptCallback_140C674C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_140C674C0() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// What the job keeps: its owner, the owner's agent, the channel, the text and the callback handed over.
struct Object_1411083F0
{
    Service_140C674C0* pOwner;   // 0x00
    Message_00000001411765B0 tAgent;   // 0x08
    Message_000000014119D330 tChannel;   // 0x30
    Str_140C674C0 tText;   // 0x58
    KeptCallback_140C674C0 tCallback;   // 0x80

    Object_1411083F0(Service_140C674C0* pOwner_, const Message_00000001411765B0& tAgent_, const Message_000000014119D330& tChannel_, const Str_140C674C0& tText_, Function_14008F8C0&& tCallback_)
        : pOwner(pOwner_), tAgent(tAgent_), tChannel(tChannel_), tText(tText_), tCallback(static_cast<Function_14008F8C0&&>(tCallback_)) {}
    Object_1411083F0(Object_1411083F0&& t)
        : pOwner(t.pOwner), tAgent(static_cast<Message_00000001411765B0&&>(t.tAgent)), tChannel(static_cast<Message_000000014119D330&&>(t.tChannel)), tText(static_cast<Str_140C674C0&&>(t.tText)), tCallback(static_cast<KeptCallback_140C674C0&&>(t.tCallback)) {}
    ~Object_1411083F0();   // 0x00000001411083F0
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140C674C0
{
    void* pVtbl;                                    // 0x00
    unsigned long long aBound[0xA8 / 8];            // 0x08

    FunctionImpl_140C674C0(Object_1411083F0&& t);   // 0x000000014110F680
};

// What the callback keeps: the stream's key and the text.
struct Sent_140C674C0
{
    int nId;   // 0x00
    Str_140C674C0 tName;   // 0x08
    Str_140C674C0 tText;   // 0x30

    Sent_140C674C0(int nId_, const Str_140C674C0& tName_, const Str_140C674C0& tText_)
        : nId(nId_), tName(tName_), tText(tText_) {}
    Sent_140C674C0(Sent_140C674C0&& t)
        : nId(t.nId), tName(static_cast<Str_140C674C0&&>(t.tName)), tText(static_cast<Str_140C674C0&&>(t.tText)) {}
};

struct SentImpl_140C674C0 : FunctionImplBase, Sent_140C674C0
{
    SentImpl_140C674C0(Sent_140C674C0&& t) : Sent_140C674C0(static_cast<Sent_140C674C0&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140C6C550
    void Invoke() override;   // 0x0000000140C6B8A0
    void GetTypeInfo() override;   // 0x0000000140C6B880
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C6B820
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C6B820
    void* GetCallable() override;   // 0x000000014005F300
};

static __forceinline Function_14008F8C0 Wrap_140C674C0(Sent_140C674C0 tKept)
{
    return Function_14008F8C0((SentImpl_140C674C0*)nullptr, static_cast<Sent_140C674C0&&>(tKept));
}
static __forceinline Function_14008F8C0 OnSent_140C674C0(const Key_140C674C0& tKey, const Str_140C674C0& tText)
{
    return Wrap_140C674C0(Sent_140C674C0(tKey.nId, tKey.tName, tText));
}
struct Service_140C674C0
{
    void* pUnknown00;                               // 0x00
    JobQueue_140C674C0* pQueue;                     // 0x08
    char aUnknown10[0x40 - 0x10];
    Message_00000001411765B0 tAgent;              // 0x40

    __forceinline void Post(const Message_000000014119D330& tChannel, const Str_140C674C0& tText, Function_14008F8C0&& tCallback)
    {
        Function_14008F8C0 tJob((FunctionImpl_140C674C0*)nullptr, Object_1411083F0(this, tAgent, tChannel, tText, static_cast<Function_14008F8C0&&>(tCallback)));
        JobQueue_140C674C0* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

struct Owner_140C674C0
{
    Services_140C674C0* pServices;              // 0x00
    Streams_140C674C0 tStreams;                 // 0x08

    void sub_0000000140C674C0(const Key_140C674C0& tKey, const Str_140C674C0& tText);
};

// Sends the text on the channel of the stream with the given key: queues a job that holds the channel, the text and a
// callback with both. Without such a channel it raises event 11 with the text instead.
// 0x0000000140C674C0
void Owner_140C674C0::sub_0000000140C674C0(const Key_140C674C0& tKey, const Str_140C674C0& tText)
{
    bool bSent = false;
    if (pServices != nullptr)
    {
        Service_140C674C0* pService = pServices->Get(g_000000014199E358);
        Channel_140C674C0 tChannel;
        Position_140C674C0 tFound = tStreams.sub_0000000140C69B10(tKey);
        if (tFound.pNode != (Node_140C674C0*)&tStreams)
        {
            tChannel.CopyFrom(tFound.pNode->tChannel);
            bSent = true;
            pService->Post(tChannel, tText, OnSent_140C674C0(tKey, tText));
        }
    }
    if (!bSent)
    {
        Client_140C674C0* pClient = (Client_140C674C0*)sub_0000000140C062C0();
        Event_140C674C0 tEvent(11, tKey);
        sub_0000000140069E00((String_140035890*)&tEvent.tText, tText.pData, Param2_140069E00{ tText.nSize });
        pClient->Raise(tEvent);
    }
}
