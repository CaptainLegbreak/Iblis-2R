typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Held_14111F640
{
    virtual void Destroy(unsigned int nFlags);
};

inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_14111F640* pHeld = pTagged->bHeap ? (Held_14111F640*)(pTagged->nValue & ~1ull) : (Held_14111F640*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

struct Key_14111F640
{
    unsigned long long nValue;
};

struct Target_14111F640;
void sub_000000014114DC20(Target_14111F640* pTarget, const Key_14111F640* pKey);   // 0x000000014114DC20

struct Channel_14111F640
{
    virtual Target_14111F640* GetTarget();
};

struct Reply_14123A930;
struct Service_14123A930
{
    virtual void Slot0(); virtual void Slot1();
    virtual Channel_14111F640* GetChannel(int nChannel);              // slot 2
    virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_14123A930* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct Node_14111F640
{
    Node_14111F640* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    Tagged14005F1C0 tCallback;          // 0x10
};

struct Map_14111F640
{
    unsigned long long nBucketCount;    // 0x00
    Node_14111F640** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                for (Node_14111F640* pNode = ppBuckets[i]; pNode;)
                {
                    Node_14111F640* pNext = pNode->pNext;
                    DestroyHeld(&pNode->tCallback);
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Owner_14111F640
{
    char unk00[0x30];
    Map_14111F640 tCallbacks;           // 0x30
    char unk48[0x50 - 0x48];
    CRITICAL_SECTION tLock;             // 0x50

    void Notify(int nChannel, unsigned long long nId)
    {
        if (Channel_14111F640* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
        {
            if (Target_14111F640* pTarget = pChannel->GetTarget())
            {
                Key_14111F640 tKey;
                tKey.nValue = nId;
                sub_000000014114DC20(pTarget, &tKey);
            }
        }
    }

    void sub_000000014111F640(int nChannel);
};

// Sends notification 0x2362BECDC0000001 to the target behind the channel, then drops every registered callback
// under the lock.
// 0x000000014111F640
void Owner_14111F640::sub_000000014111F640(int nChannel)
{
    Notify(nChannel, 0x2362BECDC0000001ull);
    EnterCriticalSection(&tLock);
    tCallbacks.Clear();
    LeaveCriticalSection(&tLock);
}
