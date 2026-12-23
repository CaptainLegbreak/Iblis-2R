struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeConditionVariable(_RTL_CONDITION_VARIABLE* pCondition);

struct sub_0000000140BC7BB0_Object;
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
// Set on the thread that runs the queue.
extern "C" __declspec(thread)
bool g_000000014182CDA8;   // 0x000000014182CDA8

struct Link_140B30E50
{
    Link_140B30E50* pNext;                  // 0x00
    Link_140B30E50* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }
    void InsertBefore(Link_140B30E50* pOther)
    {
        Unlink();
        pPrev = pOther->pPrev;
        pNext = pOther;
        pOther->pPrev = this;
        pPrev->pNext = this;
    }
};

struct Task_140B30E50
{
    void* pFunction;                        // 0x00
    void* pArgument;                        // 0x08
    Link_140B30E50 tLink;                   // 0x10

    void Init(void* pFunc, void* pArg)
    {
        tLink.pNext = nullptr;
        tLink.pPrev = nullptr;
        pFunction = pFunc;
        tLink.pNext = &tLink;
        tLink.pPrev = &tLink;
        pArgument = pArg;
    }
};

struct Queue_140B30E50
{
    char pad00[8];
    _RTL_CONDITION_VARIABLE tWake;          // 0x08
    _RTL_SRWLOCK tLock;                     // 0x10
    char pad18[0x30 - 0x18];
    char tPool[0xC8 - 0x30];                // 0x30
    _RTL_SRWLOCK tPoolLock;                 // 0xC8
    Link_140B30E50 tTasks;                  // 0xD0

    void Add(void* pFunction, void* pArgument);
};

// Queues a task: the queue's own thread adds it as it is, another one takes the lock and wakes the queue.
// 0x0000000140B30E50
void Queue_140B30E50::Add(void* pFunction, void* pArgument)
{
    AcquireSRWLockExclusive(&tPoolLock);
    Task_140B30E50* pTask = (Task_140B30E50*)sub_0000000140BC8000((sub_0000000140BC7BB0_Object*)tPool);
    ReleaseSRWLockExclusive(&tPoolLock);
    pTask->Init(pFunction, pArgument);
    if (g_000000014182CDA8)
    {
        pTask->tLink.InsertBefore(&tTasks);
    }
    else
    {
        AcquireSRWLockExclusive(&tLock);
        pTask->tLink.InsertBefore(&tTasks);
        ReleaseSRWLockExclusive(&tLock);
        WakeConditionVariable(&tWake);
    }
}
