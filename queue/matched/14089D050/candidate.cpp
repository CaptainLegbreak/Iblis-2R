extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

struct Job_14089C500
{
    char unk0x00[0xC4];
    long volatile nRefs;                    // 0xC4
};

// A counted reference to a job.
struct JobRef_14089C500
{
    Job_14089C500* pJob;

    __forceinline JobRef_14089C500(const JobRef_14089C500& tOther) : pJob(tOther.pJob)
    {
        if (pJob)
            _InterlockedExchangeAdd(&pJob->nRefs, 1);
    }
    ~JobRef_14089C500();
};

struct RefCount_14089C500
{
    void* pVtable;                          // 0x00
    long volatile nUses;                    // 0x08

    __forceinline bool TryAddRef()
    {
        long nCount = *(long*)&nUses;
        while (nCount)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct WeakRef_14089C500
{
    void* pObject;                          // 0x00
    RefCount_14089C500* pCount;             // 0x08
};

bool sub_000000014089C500(JobRef_14089C500 tJob, const WeakRef_14089C500& tTarget, int nValue);   // 0x000000014089C500

// The stored request: the job, a weak reference to its target and a value for it.
struct Request_14089D050
{
    void* pVtable;                          // 0x00
    JobRef_14089C500 tJob;                  // 0x08
    WeakRef_14089C500 tTarget;              // 0x10
    int nValue;                             // 0x20
};

// What a run works on: the job, the target made strong, and the value.
struct Work_14089D050
{
    JobRef_14089C500 tJob;                  // 0x00
    WeakRef_14089C500 tTarget;              // 0x08
    int nValue;                             // 0x18

    __forceinline explicit Work_14089D050(const Request_14089D050& tRequest)
        : tJob(tRequest.tJob)
    {
        tTarget.pObject = tRequest.tTarget.pObject;
        tTarget.pCount = tRequest.tTarget.pCount;
        RefCount_14089C500* p = tRequest.tTarget.pCount;
        if (p && !p->TryAddRef())
            tTarget.pObject = nullptr;
        nValue = tRequest.nValue;
    }
    ~Work_14089D050();   // 0x000000014089B420
};

// Runs the stored request: starts its job with the target and value (0x14089C500).
// 0x000000014089D050
bool sub_000000014089D050(Request_14089D050* pThis, void* pUnused_p)
{
    void* pUnused = pUnused_p;
    (void)pUnused;
    Work_14089D050 tWork(*pThis);
    const int nValue = tWork.nValue;
    return sub_000000014089C500(tWork.tJob, tWork.tTarget, nValue);
}
