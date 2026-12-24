struct Target_1410743A0;
// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_00000001410C9270(Target_1410743A0* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x00000001410C9270

struct Channel_1410743A0
{
    virtual Target_1410743A0* GetTarget();
};

struct Reply_1411B60C0;
struct Service_1411B60C0
{
    virtual void Slot0(); virtual void Slot1();
    virtual Channel_1410743A0* GetChannel(int nChannel);              // slot 2
    virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_1411B60C0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1411B60C0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

inline void Notify_14106D110(int nChannel, unsigned long long nId)
{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, nId, pTarget, nullptr);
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Lock_14106D110
{
    CRITICAL_SECTION* pSection;

    __forceinline Lock_14106D110(CRITICAL_SECTION& tSection) : pSection(&tSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_14106D110() { LeaveCriticalSection(pSection); }
};

extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct MessageBase1_14106D110
{
    const void* pVtbl;                      // 0x00
    ~MessageBase1_14106D110() { pVtbl = g_000000014167F0C8; }
};
extern void* g_00000001416E5810[];   // 0x00000001416E5810
struct Metadata1_14106D110
{
    char aData[0x10];
    ~Metadata1_14106D110() { sub_0000000140A02FE0(this); }
};
struct Message1_14106D110 : MessageBase1_14106D110
{
    Metadata1_14106D110 tMetadata;             // 0x08
    char aUnknown18[0x28 - 0x18];
    ~Message1_14106D110() { pVtbl = g_00000001416E5810; }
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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// blz::function: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Function_14106D110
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
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    __forceinline ~Function_14106D110() { Reset(); }
};

// Two messages, the key and the value.
struct PairNode_14106D110
{
    PairNode_14106D110* pNext;              // 0x00
    Message1_14106D110 tKey;                // 0x08
    Message1_14106D110 tValue;              // 0x30
};
struct CallbackNode_14106D110
{
    CallbackNode_14106D110* pNext;          // 0x00
    unsigned long long nKey;                // 0x08
    Function_14106D110 tCallback;           // 0x10
};

template <class Node>
struct Map_14106D110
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
                    sub_0000000140B3AC60()->Free(pNode);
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
struct SharedLock_14106D110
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

struct Listener_14106D110
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();                   // 0x18
};
void sub_00000001410B3520(void* pObject);   // 0x00000001410B3520
void sub_00000001410B18B0(void* pObject);   // 0x00000001410B18B0
void sub_00000001410B1C80(void* pMember);   // 0x00000001410B1C80
struct Object_14106FC20
{
    unsigned char pad00[0x20];
    unsigned char tMember[8];               // 0x20
};

struct Owner_14106D110
{
    char aUnknown00[0x28];
    Map_14106D110<PairNode_14106D110> tPairs;           // 0x28
    char aUnknown40[0x48 - 0x40];
    SharedLock_14106D110 tPairsLock;        // 0x48
    Object_14106FC20* pObject;              // 0x68
    CRITICAL_SECTION tObjectLock;           // 0x70
    void* pStore;                           // 0x98
    Listener_14106D110 tListener;           // 0xA0
    char aUnknownA8[0xE0 - 0xA8];
    Map_14106D110<CallbackNode_14106D110> tFirst;       // 0xE0
    char aUnknownF8[0x100 - 0xF8];
    CRITICAL_SECTION tFirstLock;            // 0x100
    char aUnknown128[0x130 - 0x128];
    Map_14106D110<CallbackNode_14106D110> tSecond;      // 0x130
    char aUnknown148[0x150 - 0x148];
    CRITICAL_SECTION tSecondLock;           // 0x150

    void sub_000000014106D110(int nChannel);
};

// Takes back the two presence callbacks from the channel with this id and empties everything that was kept for them.
// 0x000000014106D110
void Owner_14106D110::sub_000000014106D110(int nChannel)
{
    Notify_14106D110(nChannel, 0x890AB85F80000001ull);
    Notify_14106D110(nChannel, 0x890AB85F80000002ull);
    tListener.Clear();
    sub_00000001410B3520(pStore);
    tPairsLock.Lock();
    tPairs.Clear();
    tPairsLock.Unlock();
    EnterCriticalSection(&tObjectLock);
    Object_14106FC20* pKept = pObject;
    sub_00000001410B18B0(pKept);
    sub_00000001410B1C80(pKept->tMember);
    LeaveCriticalSection(&tObjectLock);
    {
        Lock_14106D110 tLock(tSecondLock);
        tSecond.Clear();
    }
    {
        Lock_14106D110 tLock(tFirstLock);
        tFirst.Clear();
    }
}
