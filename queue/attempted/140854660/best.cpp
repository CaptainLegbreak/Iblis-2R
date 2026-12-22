// iblis: std:c++17
#include <atomic>
// Takes the next job for the resource (from a locked reference to the source); with a job it is set up and counted,
// and when every expected part has arrived the resource goes from state 1 to 2 (dropping the live count unless it is
// detached); without one the resource is marked failed (state 3, dropping the live count if it was live) and counted.
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" char _InterlockedCompareExchange8(char volatile* pTarget, char nExchange, char nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchange8, _InterlockedCompareExchange8, _InterlockedExchangeAdd, _InterlockedCompareExchange)

extern long g_0000000141E4AFCC;   // 0x0000000141E4AFCC

struct Resource_14084C910
{
    int n00;                            // 0x00
    volatile char nState;               // 0x04
    char pad05[0x1F];
    bool bDetached;                     // 0x24
    char pad25[0xF];
    std::atomic<int> nArrived;          // 0x34
};

struct RefCount_140854660
{
    void* pVtbl;                        // 0x00
    long volatile nUses;                // 0x08
    long volatile nWeaks;               // 0x0C
    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
struct Source_140854660;
struct Weak_140854660
{
    Source_140854660* pObject;          // 0x00
    RefCount_140854660* pRep;           // 0x08
};
struct Locked_140854660
{
    Source_140854660* pObject;          // 0x00
    RefCount_140854660* pRep;           // 0x08
    Locked_140854660(const Weak_140854660& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
    Locked_140854660(const Locked_140854660& t);
    ~Locked_140854660();

};
struct Job_140854660;
Job_140854660* sub_000000014084D7A0(Locked_140854660 tSource);   // 0x000000014084D7A0
struct Holder_140854660
{
    Resource_14084C910* pResource;      // 0x00
};
void sub_000000014084CD60(Holder_140854660* pHolder, Job_140854660* pJob, int nIndex);   // 0x000000014084CD60

struct Loader_140854660
{
    char pad000[0xC0];
    int nIndex;                         // 0xC0
    char pad0C4[4];
    Weak_140854660 tSource;             // 0xC8
    int nExpected;                      // 0xD8
    char pad0DC[4];
    Holder_140854660 tHolder;           // 0xE0
};

// 0x0000000140854660
bool sub_0000000140854660(Loader_140854660* pThis)
{
    Job_140854660* pJob = sub_000000014084D7A0(Locked_140854660(pThis->tSource));
    Holder_140854660* pHolder = &pThis->tHolder;
    if (pJob)
    {
        sub_000000014084CD60(pHolder, pJob, pThis->nIndex);
        _InterlockedExchangeAdd((long volatile*)&pHolder->pResource->nArrived, 1);
        if (pHolder->pResource->nArrived == pThis->nExpected)
        {
            Resource_14084C910* pResource = pHolder->pResource;
            if (_InterlockedCompareExchange8(&pResource->nState, 2, 1) == 1 && !pResource->bDetached)
                _InterlockedExchangeAdd(&g_0000000141E4AFCC, -1);
        }
        return true;
    }
    Resource_14084C910* pResource = pHolder->pResource;
    unsigned char nOld = _InterlockedExchange8(&pResource->nState, 3);
    if (!pResource->bDetached && nOld <= 1)
        _InterlockedExchangeAdd(&g_0000000141E4AFCC, -1);
    pHolder->pResource->nArrived.fetch_add(1);
    return false;
}
