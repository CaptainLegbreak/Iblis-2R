extern "C" void _mm_pause(void);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangePointer, _InterlockedExchangeAdd16)

struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeConditionVariable(_RTL_CONDITION_VARIABLE* pCondition);

struct ListHead_1407C1440
{
    ListHead_1407C1440* pNext;              // 0x00
    ListHead_1407C1440* pPrev;              // 0x08
};

struct Queue_1407C1130
{
    _RTL_CONDITION_VARIABLE tWake;          // 0x00
    _RTL_SRWLOCK tLock;                     // 0x08
    void* volatile pLock;                   // 0x10: holds its own address while taken
    ListHead_1407C1440 aLists[3];           // 0x18
};

struct Job_1407C1130
{
    char unk0x00[0x28];
    short volatile nQueued;                 // 0x28
    char unk0x2A[6];
    ListHead_1407C1440 tLink;               // 0x30
};

// Appends the job to the queue's list for its priority and wakes one waiting worker.
// 0x00000001407C1130
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority)
{
    void* volatile* pLock = &pQueue->pLock;
    while (_InterlockedExchangePointer(pLock, (void*)pLock))
    {
        do
        {
            _mm_pause();
        }
        while (*pLock);
    }

    ListHead_1407C1440* pNode = &pJob->tLink;
    ListHead_1407C1440* pList = &pQueue->aLists[nPriority];
    pNode->pPrev = pList->pPrev;
    pNode->pNext = pList;
    pList->pPrev = pNode;
    pNode->pPrev->pNext = pNode;
    _InterlockedExchangeAdd16(&pJob->nQueued, 1);

    *pLock = nullptr;
    AcquireSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
    ReleaseSRWLockExclusive(&pQueue->tLock);
}
