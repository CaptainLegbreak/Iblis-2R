// iblis: tls:exe
// iblis: std:c++17
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeAllConditionVariable(_RTL_CONDITION_VARIABLE* pCondition);

struct sub_0000000140B4D810_Object;
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
// Set on the thread that holds the queue's lock.
extern "C" unsigned long _tls_index;   // 0x00000001435B44C8
thread_local bool t_bHoldingLock;

struct Place { };
inline void* operator new(unsigned long long, void* p, Place) { return p; }
struct Link_140AB6E90
{
    Link_140AB6E90* pNext;                  // 0x00
    Link_140AB6E90* pPrev;                  // 0x08

    Link_140AB6E90() { }
    void Reset() { pNext = this; pPrev = this; }
    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }
    void InsertBefore(Link_140AB6E90* pOther)
    {
        pPrev = pOther->pPrev;
        pNext = pOther;
        pOther->pPrev = this;
        pPrev->pNext = this;
    }
};

struct Task_140AB6E90
{
    void* pFunction;                        // 0x00
    void* pArgument;                        // 0x08
    Link_140AB6E90 tLink;                   // 0x10

    Task_140AB6E90(void* pFunc, void* pArg) { pFunction = pFunc; pArgument = pArg; }
};

struct Queue_140AB6E90
{
    char pad00[8];
    _RTL_CONDITION_VARIABLE tWake;          // 0x08
    _RTL_SRWLOCK tLock;                     // 0x10
    char pad18[0x30 - 0x18];
    char tPool[0xC8 - 0x30];                // 0x30
    _RTL_SRWLOCK tPoolLock;                 // 0xC8
    Link_140AB6E90 tTasks;                  // 0xD0

    void Add(void* pFunction, void* pArgument);
};

// Queues a task: the queue's own thread adds it as it is, another one takes the lock and wakes the queue.
// 0x0000000140AB6E90
void Queue_140AB6E90::Add(void* pFunction, void* pArgument)
{
    AcquireSRWLockExclusive(&tPoolLock);
    void* const pMemory = sub_0000000140B4DC60((sub_0000000140B4D810_Object*)tPool);
    ReleaseSRWLockExclusive(&tPoolLock);
    Task_140AB6E90* const pTask = new (pMemory, Place()) Task_140AB6E90(pFunction, pArgument);
    pTask->tLink.Reset();
    if (t_bHoldingLock)
    {
        pTask->tLink.InsertBefore(&tTasks);
    }
    else
    {
        AcquireSRWLockExclusive(&tLock);
        pTask->tLink.Unlink();
        pTask->tLink.InsertBefore(&tTasks);
        ReleaseSRWLockExclusive(&tLock);
        WakeAllConditionVariable(&tWake);
    }
}
