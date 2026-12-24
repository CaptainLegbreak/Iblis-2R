#include <chrono>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

using Nanoseconds_140C086E0 = std::chrono::duration<unsigned long long, std::nano>;

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    return 1000000000ull * (nCounter / nFrequency) + 1000000000ull * (nCounter % nFrequency) / nFrequency;
}

struct Node_1404A9D50
{
    Node_1404A9D50* pNext;                      // 0x00
    unsigned long long nIndex;                  // 0x08
};

struct Iterator_1404A9D50
{
    Node_1404A9D50* pNode;                      // 0x00
    Node_1404A9D50** ppBucket;                  // 0x08
    Node_1404A9D50** ppEnd;                     // 0x10

    void Advance()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
};

struct Map_1404A9D50
{
    unsigned long long nBuckets;                // 0x00
    Node_1404A9D50** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10

    Iterator_1404A9D50 Begin()
    {
        Iterator_1404A9D50 tBegin;
        if (!ppBuckets)
        {
            tBegin.pNode = nullptr;
            tBegin.ppBucket = nullptr;
            tBegin.ppEnd = nullptr;
            return tBegin;
        }
        tBegin.pNode = *ppBuckets;
        tBegin.ppBucket = ppBuckets;
        tBegin.ppEnd = ppBuckets + nBuckets;
        if (!tBegin.pNode)
            tBegin.Advance();
        return tBegin;
    }
    Iterator_1404A9D50 Erase(Iterator_1404A9D50 tWhere);   // 0x00000001404A9D50
};

// A task that runs in steps: IsPending says whether another step is due.
struct Task_140C086E0
{
    virtual void Slot0();
    virtual bool IsPending();
    virtual void Step();
};

// The pending-task scheduler inside the manager member.
struct Scheduler_140C086E0
{
    unsigned long long nLastRun;             // 0x00
    char aPad8[0x3CE8];
    Map_1404A9D50 tPending;                  // 0x3CF0
    char aPad3D08[0x8];
    Task_140C086E0* apTasks[0x2B];           // 0x3D10

    // Runs pending steps, at most once a second and five at a time; drops the tasks that are done.
    void Update()
    {
        struct { unsigned long long v; } nNowHeld;   // non-original: a one-member struct decides the register
    nNowHeld.v = TIME_GetNanoseconds();
        if ((unsigned long long)((long long)(nNowHeld.v - nLastRun) / 1000000) < 1000 || !tPending.nCount)
            return;
        nLastRun = nNowHeld.v;
        unsigned long long nSteps = 0;
        Iterator_1404A9D50 it;
        it = tPending.Begin();
        while (it.pNode)
        {
            unsigned long long nIndex = it.pNode->nIndex;
            while (apTasks[nIndex]->IsPending())
            {
                apTasks[nIndex]->Step();
                if (++nSteps == 5)
                    return;
            }
            it = tPending.Erase(it);
        }
    }
};

struct Manager_C84210
{
    char aPad0[0x68];                        // 0x00
    Scheduler_140C086E0 tManager;            // 0x68
    void* tLock;                             // 0x3ED0
};
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0

struct LockGuard_140C086E0
{
    void* tLock;

    LockGuard_140C086E0(void* pSRWLock)
        : tLock(pSRWLock)
    {
        AcquireSRWLockExclusive(tLock);
    }
    ~LockGuard_140C086E0()
    {
        ReleaseSRWLockExclusive(tLock);
    }
};

// Runs up to five steps of the pending tasks, at most once a second, and drops the tasks that are done.
// 0x0000000140C086E0
void sub_0000000140C086E0()
{
    Manager_C84210* pManager = sub_0000000140C088E0();
    void* tLock = &pManager->tLock;
    AcquireSRWLockExclusive(tLock);
    pManager->tManager.Update();
    ReleaseSRWLockExclusive(tLock);
}
