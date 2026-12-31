#include <atomic>
#include <emmintrin.h>

struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

struct RefCount_140749EC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool AddUse()
    {
        int nCount;
        do
        {
            nCount = nUses.load(std::memory_order_relaxed);
            if (nCount == 0)
                return false;
        } while (!nUses.compare_exchange_weak(nCount, nCount + 1));
        return true;
    }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) == 1)
                DeleteThis();
        }
    }
};
struct Job_140749EC0
{
    int nState;                             // 0x00

    bool IsRunning() const
    {
        // non-original: there and back through a vector, which folds away; it keeps the load apart from the compare.
        const int n = _mm_cvtsi128_si32(_mm_cvtsi32_si128(nState));
        return n < 3;
    }
};
struct Weak_140749EC0
{
    Job_140749EC0* p;                       // 0x00
    RefCount_140749EC0* pRep;               // 0x08
};
struct Shared_140749EC0
{
    Job_140749EC0* p;                       // 0x00
    RefCount_140749EC0* pRep;               // 0x08

    __forceinline Shared_140749EC0(const Weak_140749EC0& t) : p(nullptr), pRep(nullptr)
    {
        RefCount_140749EC0* const pWeak = t.pRep;
        if (pWeak && pWeak->AddUse())
        {
            p = t.p;
            pRep = pWeak;
        }
    }
    bool IsRunning() const { return p && p->IsRunning(); }
    Job_140749EC0* Get() const { return p; }
    __forceinline ~Shared_140749EC0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Node_140749EC0
{
    Node_140749EC0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Weak_140749EC0 tJob;                    // 0x10
};
struct IteratorBase_140749EC0
{
    Node_140749EC0* pNode;                  // 0x00
    Node_140749EC0** ppBucket;              // 0x08
    Node_140749EC0** ppEnd;                 // 0x10

    void NextBucket()
    {
        ++ppBucket;
        while (ppBucket < ppEnd)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
            ++ppBucket;
        }
    }
    void operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            NextBucket();
    }
};
struct Iterator_140749EC0 : IteratorBase_140749EC0
{
    Iterator_140749EC0(const IteratorBase_140749EC0& t) : IteratorBase_140749EC0(t) {}
};
struct Map_140749EC0
{
    unsigned long long nBuckets;            // 0x00
    Node_140749EC0** ppBuckets;             // 0x08

    IteratorBase_140749EC0 begin() const
    {
        IteratorBase_140749EC0 t;
        if (ppBuckets)
        {
            t.pNode = *ppBuckets;
            t.ppBucket = ppBuckets;
            t.ppEnd = ppBuckets + nBuckets;
            if (!t.pNode)
                t.NextBucket();
        }
        else
        {
            t.pNode = nullptr;
            t.ppBucket = nullptr;
            t.ppEnd = nullptr;
        }
        return t;
    }
};
struct Manager_140749EC0
{
    _RTL_CRITICAL_SECTION tLock;            // 0x00
    Map_140749EC0 tJobs;                    // 0x28
};
struct Guard_140749EC0
{
    _RTL_CRITICAL_SECTION* p;

    Guard_140749EC0(_RTL_CRITICAL_SECTION* pLock) : p(pLock) { EnterCriticalSection(p); }
    ~Guard_140749EC0() { LeaveCriticalSection(p); }
};

struct ListHead_140750BF0;
struct Queue_140750BF0;
struct Pools
{
    char aUnk0x00[0x1A0];
    Queue_140750BF0* pQueue;                // 0x1A0

};
Pools* sub_0000000140750C80();   // 0x0000000140750C80
bool sub_0000000140750DD0(ListHead_140750BF0* pList, Queue_140750BF0* pQueue, void* pArg3, char nArg4);   // 0x0000000140750DD0

// Runs queued jobs until none of those in the table is at work any more.
// 0x0000000140749EC0
void sub_0000000140749EC0(Manager_140749EC0* pManager)
{
    bool bRunning;
    do
    {
        bRunning = false;
        while (sub_0000000140750DD0(nullptr, sub_0000000140750C80()->pQueue, nullptr, 2)) {}
        Sleep(0);
        {
            const Guard_140749EC0 tGuard(&pManager->tLock);
            for (Iterator_140749EC0 it = pManager->tJobs.begin(); it.pNode; ++it)
            {
                const Shared_140749EC0 tJob(it.pNode->tJob);
                if (tJob.p && tJob.p->IsRunning())
                {
                    bRunning = true;
                    break;
                }
            }
        }
        if (bRunning)
            Sleep(1);
    } while (bRunning);
}
