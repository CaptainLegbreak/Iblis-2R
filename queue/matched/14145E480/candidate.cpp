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

class Source_14145E480
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool HasData();
};

struct QueueA_14145E480
{
    char pad0[0x10];
    void* pHead;                            // 0x10
};

struct QueueB_14145E480
{
    char pad0[0x18];
    void* pHead;                            // 0x18
};

struct LockedSource_14145E480 : Source_14145E480
{
    char pad8[8];
    volatile bool bEnabled;                 // 0x10, read once as a byte (an atomic flag)
};

struct Stream_14145E480
{
    char pad0[0x28];
    CRITICAL_SECTION tLock;                 // 0x28
    QueueA_14145E480* pQueueA;              // 0x50
    char pad58[8];
    QueueB_14145E480* pQueueB;              // 0x60
    char pad68[0xB0 - 0x68];
    Source_14145E480* pSource;              // 0xB0
    char padB8[0xD0 - 0xB8];
    LockedSource_14145E480* pLockedSource;  // 0xD0
};

// True when the locked source has data, or when nothing is queued and the source has data.
// 0x000000014145E480
bool sub_000000014145E480(Stream_14145E480* pThis)
{
    bool bQueued = pThis->pQueueA->pHead != nullptr || pThis->pQueueB->pHead != nullptr;
    bool bSourceData = pThis->pSource->HasData();
    if (pThis->pLockedSource->bEnabled)
    {
        EnterCriticalSection(&pThis->tLock);
        bool bLockedData = pThis->pLockedSource->HasData();
        LeaveCriticalSection(&pThis->tLock);
        if (bLockedData)
            return true;
    }
    return !bQueued && bSourceData;
}
