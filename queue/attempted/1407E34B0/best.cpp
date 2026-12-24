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

extern long g_0000000141D5BD1C;   // 0x0000000141D5BD1C

struct Resource_1407DB7D0
{
    int n00;                            // 0x00
    volatile char nState;               // 0x04
    char pad05[0x1F];
    bool bDetached;                     // 0x24
    char pad25[0xF];
    std::atomic<int> nArrived;          // 0x34
};

struct RefCount_1407E34B0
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
struct Source_1407E34B0;
struct Weak_1407E34B0
{
    Source_1407E34B0* pObject;          // 0x00
    RefCount_1407E34B0* pRep;           // 0x08
};
struct Locked_1407E34B0
{
    Source_1407E34B0* pObject;          // 0x00
    RefCount_1407E34B0* pRep;           // 0x08
    Locked_1407E34B0(const Weak_1407E34B0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
    Locked_1407E34B0(const Locked_1407E34B0& t);
    ~Locked_1407E34B0();

};
struct Job_1407E34B0;
Job_1407E34B0* sub_00000001407DC660(Locked_1407E34B0 tSource);   // 0x00000001407DC660
struct Holder_1407E34B0
{
    Resource_1407DB7D0* pResource;      // 0x00
};
void sub_00000001407DBC20(Holder_1407E34B0* pHolder, Job_1407E34B0* pJob, int nIndex);   // 0x00000001407DBC20

struct Loader_1407E34B0
{
    char pad000[0xC0];
    int nIndex;                         // 0xC0
    char pad0C4[4];
    Weak_1407E34B0 tSource;             // 0xC8
    int nExpected;                      // 0xD8
    char pad0DC[4];
    Holder_1407E34B0 tHolder;           // 0xE0
};

// 0x00000001407E34B0
bool sub_00000001407E34B0(Loader_1407E34B0* pThis)
{
    Job_1407E34B0* pJob = sub_00000001407DC660(Locked_1407E34B0(pThis->tSource));
    Holder_1407E34B0* pHolder = &pThis->tHolder;
    if (pJob)
    {
        sub_00000001407DBC20(pHolder, pJob, pThis->nIndex);
        _InterlockedExchangeAdd((long volatile*)&pHolder->pResource->nArrived, 1);
        if (pHolder->pResource->nArrived == pThis->nExpected)
        {
            Resource_1407DB7D0* pResource = pHolder->pResource;
            if (_InterlockedCompareExchange8(&pResource->nState, 2, 1) == 1 && !pResource->bDetached)
                _InterlockedExchangeAdd(&g_0000000141D5BD1C, -1);
        }
        return true;
    }
    Resource_1407DB7D0* pResource = pHolder->pResource;
    unsigned char nOld = _InterlockedExchange8(&pResource->nState, 3);
    if (!pResource->bDetached && nOld <= 1)
        _InterlockedExchangeAdd(&g_0000000141D5BD1C, -1);
    pHolder->pResource->nArrived.fetch_add(1);
    return false;
}
