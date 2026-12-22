extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

struct CRITICAL_SECTION { char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

// A counted job linked into the queue through pNext.
struct Job_1407FF4A0
{
    const void* pVtbl;                      // 0x00
    volatile long nRefs;                    // 0x08
    char pad0C[0x14];
    Job_1407FF4A0* pNext;                   // 0x20
};

// A list of job pointers (nulls allowed).
struct JobList_1407FF4A0
{
    Job_1407FF4A0** ppJobs;                 // 0x00
    unsigned int nCount;                    // 0x08
};

// A locked singly linked job queue with a pending count.
struct JobQueue_1407FF4A0
{
    char pad00[0x38];
    Job_1407FF4A0* pTail;                   // 0x38
    Job_1407FF4A0* volatile pHead;          // 0x40
    volatile long nPending;                 // 0x48
    char pad4C[4];
    CRITICAL_SECTION tLock;                 // 0x50
};

struct Guard_1407FF4A0
{
    CRITICAL_SECTION& tLock;
    Guard_1407FF4A0(CRITICAL_SECTION& t) : tLock(t) { EnterCriticalSection(&tLock); }
    ~Guard_1407FF4A0() { LeaveCriticalSection(&tLock); }
};

// Takes a reference on every job in the list, chains them, appends the chain to the queue and adds to the count.
// 0x00000001407FF4A0
void sub_00000001407FF4A0(JobQueue_1407FF4A0* pQueue, JobList_1407FF4A0* pList)
{
    int nAdded = 0;
    Job_1407FF4A0* pLast = 0;
    Job_1407FF4A0* pFirst = 0;
    unsigned int nCount = pList->nCount;
    Job_1407FF4A0** ppJob = pList->ppJobs;
    for (unsigned int n = 0; n < nCount; n++, ppJob++)
    {
        if (*ppJob)
        {
            _InterlockedIncrement(&(*ppJob)->nRefs);
            Job_1407FF4A0* pJob = *ppJob;
            if (pLast)
                pLast->pNext = pJob;
            nAdded++;
            pLast = pJob;
            pFirst = pFirst ? pFirst : pJob;
        }
    }
    {
        Guard_1407FF4A0 tGuard(pQueue->tLock);
        if (!pQueue->pHead)
            pQueue->pHead = pFirst;
        else
            pQueue->pTail->pNext = pFirst;
        pQueue->pTail = pLast;
    }
    _InterlockedExchangeAdd(&pQueue->nPending, nAdded);
}
