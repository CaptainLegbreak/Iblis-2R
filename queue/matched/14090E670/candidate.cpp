extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

struct Job_14090DB20
{
    char unk0x00[0xC4];
    long volatile nRefs;                    // 0xC4
};

// A counted reference to a job.
struct JobRef_14090DB20
{
    Job_14090DB20* pJob;

    __forceinline JobRef_14090DB20(const JobRef_14090DB20& tOther) : pJob(tOther.pJob)
    {
        if (pJob)
            _InterlockedExchangeAdd(&pJob->nRefs, 1);
    }
    ~JobRef_14090DB20();
};

struct RefCount_14090DB20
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

struct WeakRef_14090DB20
{
    void* pObject;                          // 0x00
    RefCount_14090DB20* pCount;             // 0x08
};

bool sub_000000014090DB20(JobRef_14090DB20 tJob, const WeakRef_14090DB20& tTarget, int nValue);   // 0x000000014090DB20

// The stored request: the job, a weak reference to its target and a value for it.
struct Request_14090E670
{
    void* pVtable;                          // 0x00
    JobRef_14090DB20 tJob;                  // 0x08
    WeakRef_14090DB20 tTarget;              // 0x10
    int nValue;                             // 0x20
};

// What a run works on: the job, the target made strong, and the value.
struct Work_14090E670
{
    JobRef_14090DB20 tJob;                  // 0x00
    WeakRef_14090DB20 tTarget;              // 0x08
    int nValue;                             // 0x18

    __forceinline explicit Work_14090E670(const Request_14090E670& tRequest)
        : tJob(tRequest.tJob)
    {
        tTarget.pObject = tRequest.tTarget.pObject;
        tTarget.pCount = tRequest.tTarget.pCount;
        RefCount_14090DB20* p = tRequest.tTarget.pCount;
        if (p && !p->TryAddRef())
            tTarget.pObject = nullptr;
        nValue = tRequest.nValue;
    }
    ~Work_14090E670();   // 0x000000014090CA40
};

// Runs the stored request: starts its job with the target and value (0x14090DB20).
// 0x000000014090E670
bool sub_000000014090E670(Request_14090E670* pThis, void* pUnused_p)
{
    void* pUnused = pUnused_p;
    (void)pUnused;
    Work_14090E670 tWork(*pThis);
    const int nValue = tWork.nValue;
    return sub_000000014090DB20(tWork.tJob, tWork.tTarget, nValue);
}
