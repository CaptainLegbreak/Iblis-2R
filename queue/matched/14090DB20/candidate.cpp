extern "C" char _InterlockedCompareExchange8(char volatile* pTarget, char nExchange, char nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange8, _InterlockedExchange8, _InterlockedCompareExchange)

void sub_000000014090D6F0(void* pItem);   // 0x000000014090D6F0
// iblis: differs the item is passed in rcx

// The shared count block: the use count sits after the vtable.
struct RefCount_14090DB20
{
    void* pVtable;                          // 0x00
    long volatile nUses;                    // 0x08

    // Adds a use unless the count already reached zero.
    __forceinline bool TryAddRef()
    {
        long nCount = nUses;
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

// A strong reference made from a weak one; the object is dropped when the use count is already zero.
struct SharedRef_14090DB20
{
    void* pObject;                          // 0x00
    RefCount_14090DB20* pCount;             // 0x08

    __forceinline explicit SharedRef_14090DB20(const WeakRef_14090DB20& tWeak) : pObject(tWeak.pObject), pCount(tWeak.pCount)
    {
        if (pCount && !pCount->TryAddRef())
            pObject = nullptr;
    }
    SharedRef_14090DB20(const SharedRef_14090DB20& tOther);
    ~SharedRef_14090DB20();
};

struct Slot_14090DB20
{
    char unk0x00[0x10];
    void Set(SharedRef_14090DB20 tValue);   // 0x000000014097E760
};

struct Job_14090DB20
{
    char unk0x00[0xC8];
    char volatile nState;                   // 0xC8: 2 ready, 3 running, 4 done
    char unk0xC9[0xD8 - 0xC9];
    Slot_14090DB20 tTarget;                 // 0xD8
};
void sub_000000014090CDB0(Job_14090DB20* pJob, int nValue);   // 0x000000014090CDB0

// A counted reference to a job, released when it goes.
struct JobRef_14090DB20
{
    Job_14090DB20* pJob;

    JobRef_14090DB20(const JobRef_14090DB20& tOther);
    ~JobRef_14090DB20()
    {
        if (pJob)
            sub_000000014090D6F0(pJob);
    }
    Job_14090DB20* operator->() const { return pJob; }
};

// Starts the job if it is ready: moves it to running, hands it the target, runs it with nValue and marks
// it done. Returns false when the job was not ready.
// 0x000000014090DB20
bool sub_000000014090DB20(JobRef_14090DB20 tJob, const WeakRef_14090DB20& tTarget, int nValue)
{
    if (_InterlockedCompareExchange8(&tJob->nState, 3, 2) != 2)
        return false;
    Slot_14090DB20* pSlot = &tJob->tTarget;
    pSlot->Set(SharedRef_14090DB20(tTarget));
    sub_000000014090CDB0(tJob.pJob, nValue);
    _InterlockedExchange8(&tJob->nState, 4);
    return true;
}
