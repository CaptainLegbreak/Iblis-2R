extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

struct CRITICAL_SECTION { char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

// A counted job linked into the queue through pNext.
struct Job_14078E380
{
    const void* pVtbl;                      // 0x00
    volatile long nRefs;                    // 0x08
    char pad0C[0x14];
    Job_14078E380* pNext;                   // 0x20
};

// A list of job pointers (nulls allowed).
struct JobList_14078E380
{
    Job_14078E380** ppJobs;                 // 0x00
    unsigned int nCount;                    // 0x08
};

// A locked singly linked job queue with a pending count.
struct JobQueue_14078E380
{
    char pad00[0x38];
    Job_14078E380* pTail;                   // 0x38
    Job_14078E380* volatile pHead;          // 0x40
    volatile long nPending;                 // 0x48
    char pad4C[4];
    CRITICAL_SECTION tLock;                 // 0x50
};

struct Guard_14078E380
{
    CRITICAL_SECTION& tLock;
    Guard_14078E380(CRITICAL_SECTION& t) : tLock(t) { EnterCriticalSection(&tLock); }
    ~Guard_14078E380() { LeaveCriticalSection(&tLock); }
};

// Takes a reference on every job in the list, chains them, appends the chain to the queue and adds to the count.
// 0x000000014078E380
void sub_000000014078E380(JobQueue_14078E380* pQueue, JobList_14078E380* pList)
{
    int nAdded = 0;
    Job_14078E380* pLast = 0;
    Job_14078E380* pFirst = 0;
    unsigned int nCount = pList->nCount;
    Job_14078E380** ppJob = pList->ppJobs;
    for (unsigned int n = 0; n < nCount; n++, ppJob++)
    {
        if (*ppJob)
        {
            _InterlockedIncrement(&(*ppJob)->nRefs);
            Job_14078E380* pJob = *ppJob;
            if (pLast)
                pLast->pNext = pJob;
            nAdded++;
            pLast = pJob;
            pFirst = pFirst ? pFirst : pJob;
        }
    }
    {
        Guard_14078E380 tGuard(pQueue->tLock);
        if (!pQueue->pHead)
            pQueue->pHead = pFirst;
        else
            pQueue->pTail->pNext = pFirst;
        pQueue->pTail = pLast;
    }
    _InterlockedExchangeAdd(&pQueue->nPending, nAdded);
}
