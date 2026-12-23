struct Target_1410F8740;
// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_000000014114D8B0(Target_1410F8740* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x000000014114D8B0

struct Channel_1410F8740
{
    virtual Target_1410F8740* GetTarget();
};

struct Reply_14123A930;
struct Service_14123A930
{
    virtual void Slot0(); virtual void Slot1();
    virtual Channel_1410F8740* GetChannel(int nChannel);              // slot 2
    virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_14123A930* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

inline void Notify_1410F13F0(int nChannel, unsigned long long nId)
{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, nId, pTarget, nullptr);
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Lock_1410F13F0
{
    CRITICAL_SECTION* pSection;

    __forceinline Lock_1410F13F0(CRITICAL_SECTION& tSection) : pSection(&tSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_1410F13F0() { LeaveCriticalSection(pSection); }
};

extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct MessageBase1_1410F13F0
{
    const void* pVtbl;                      // 0x00
    ~MessageBase1_1410F13F0() { pVtbl = g_000000014176C5F0; }
};
extern void* g_00000001417D2E00[];   // 0x00000001417D2E00
struct Metadata1_1410F13F0
{
    char aData[0x10];
    ~Metadata1_1410F13F0() { sub_0000000140A7CCF0(this); }
};
struct Message1_1410F13F0 : MessageBase1_1410F13F0
{
    Metadata1_1410F13F0 tMetadata;             // 0x08
    char aUnknown18[0x28 - 0x18];
    ~Message1_1410F13F0() { pVtbl = g_00000001417D2E00; }
};

struct FunctionImplBase
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// blz::function: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Function_1410F13F0
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get() { return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this; }
    __forceinline void Reset()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline ~Function_1410F13F0() { Reset(); }
};

// Two messages, the key and the value.
struct PairNode_1410F13F0
{
    PairNode_1410F13F0* pNext;              // 0x00
    Message1_1410F13F0 tKey;                // 0x08
    Message1_1410F13F0 tValue;              // 0x30
};
struct CallbackNode_1410F13F0
{
    CallbackNode_1410F13F0* pNext;          // 0x00
    unsigned long long nKey;                // 0x08
    Function_1410F13F0 tCallback;           // 0x10
};

template <class Node>
struct Map_1410F13F0
{
    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node* pNext = pNode->pNext;
                    pNode->~Node();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct SRWLOCK
{
    void* p;
};
struct CONDITION_VARIABLE
{
    void* p;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK* pLock);
extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableSRW(CONDITION_VARIABLE* pCondition, SRWLOCK* pLock, unsigned long nMilliseconds, unsigned long nFlags);
extern "C" __declspec(dllimport) void __stdcall WakeAllConditionVariable(CONDITION_VARIABLE* pCondition);

// A lock for one writer or several readers: the state's top bit stands for the writer, the rest counts the readers.
struct SharedLock_1410F13F0
{
    SRWLOCK tMutex;                         // 0x00
    CONDITION_VARIABLE tEntry;              // 0x08
    CONDITION_VARIABLE tReaders;            // 0x10
    unsigned int nState;                    // 0x18

    __forceinline void Lock()
    {
        AcquireSRWLockExclusive(&tMutex);
        while (nState & 0x80000000)
            SleepConditionVariableSRW(&tEntry, &tMutex, 0xFFFFFFFF, 0);
        nState |= 0x80000000;
        while (nState & 0x7FFFFFFF)
            SleepConditionVariableSRW(&tReaders, &tMutex, 0xFFFFFFFF, 0);
        ReleaseSRWLockExclusive(&tMutex);
    }
    __forceinline void Unlock()
    {
        AcquireSRWLockExclusive(&tMutex);
        nState = 0;
        WakeAllConditionVariable(&tEntry);
        ReleaseSRWLockExclusive(&tMutex);
    }
};

struct Listener_1410F13F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();                   // 0x18
};
void sub_0000000141137B60(void* pObject);   // 0x0000000141137B60
void sub_0000000141135EF0(void* pObject);   // 0x0000000141135EF0
void sub_00000001411362C0(void* pMember);   // 0x00000001411362C0
struct Object_1410F3F00
{
    unsigned char pad00[0x20];
    unsigned char tMember[8];               // 0x20
};

struct Owner_1410F13F0
{
    char aUnknown00[0x28];
    Map_1410F13F0<PairNode_1410F13F0> tPairs;           // 0x28
    char aUnknown40[0x48 - 0x40];
    SharedLock_1410F13F0 tPairsLock;        // 0x48
    Object_1410F3F00* pObject;              // 0x68
    CRITICAL_SECTION tObjectLock;           // 0x70
    void* pStore;                           // 0x98
    Listener_1410F13F0 tListener;           // 0xA0
    char aUnknownA8[0xE0 - 0xA8];
    Map_1410F13F0<CallbackNode_1410F13F0> tFirst;       // 0xE0
    char aUnknownF8[0x100 - 0xF8];
    CRITICAL_SECTION tFirstLock;            // 0x100
    char aUnknown128[0x130 - 0x128];
    Map_1410F13F0<CallbackNode_1410F13F0> tSecond;      // 0x130
    char aUnknown148[0x150 - 0x148];
    CRITICAL_SECTION tSecondLock;           // 0x150

    void sub_00000001410F13F0(int nChannel);
};

// Takes back the two presence callbacks from the channel with this id and empties everything that was kept for them.
// 0x00000001410F13F0
void Owner_1410F13F0::sub_00000001410F13F0(int nChannel)
{
    Notify_1410F13F0(nChannel, 0x890AB85F80000001ull);
    Notify_1410F13F0(nChannel, 0x890AB85F80000002ull);
    tListener.Clear();
    sub_0000000141137B60(pStore);
    tPairsLock.Lock();
    tPairs.Clear();
    tPairsLock.Unlock();
    EnterCriticalSection(&tObjectLock);
    Object_1410F3F00* pKept = pObject;
    sub_0000000141135EF0(pKept);
    sub_00000001411362C0(pKept->tMember);
    LeaveCriticalSection(&tObjectLock);
    {
        Lock_1410F13F0 tLock(tSecondLock);
        tSecond.Clear();
    }
    {
        Lock_1410F13F0 tLock(tFirstLock);
        tFirst.Clear();
    }
}
