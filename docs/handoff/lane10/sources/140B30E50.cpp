struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeConditionVariable(_RTL_CONDITION_VARIABLE* pCondition);

struct sub_0000000140B4D810_Object;
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
// Set on the thread that runs the queue.
extern "C" __declspec(thread)
bool g_000000014182CDA8;   // 0x000000014182CDA8

struct Link_140AB6E90
{
    Link_140AB6E90* pNext;                  // 0x00
    Link_140AB6E90* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }
    void InsertBefore(Link_140AB6E90* pOther)
    {
        Unlink();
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
    Task_140AB6E90* pTask = (Task_140AB6E90*)sub_0000000140B4DC60((sub_0000000140B4D810_Object*)tPool);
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
