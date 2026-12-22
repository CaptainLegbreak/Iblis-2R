#include <chrono>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

using Nanoseconds_140C84010 = std::chrono::duration<unsigned long long, std::nano>;

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    return 1000000000ull * (nCounter / nFrequency) + 1000000000ull * (nCounter % nFrequency) / nFrequency;
}

struct Node_140518110
{
    Node_140518110* pNext;                      // 0x00
    unsigned long long nIndex;                  // 0x08
};

struct Iterator_140518110
{
    Node_140518110* pNode;                      // 0x00
    Node_140518110** ppBucket;                  // 0x08
    Node_140518110** ppEnd;                     // 0x10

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

struct Map_140518110
{
    unsigned long long nBuckets;                // 0x00
    Node_140518110** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10

    Iterator_140518110 Begin()
    {
        Iterator_140518110 tBegin;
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
    Iterator_140518110 Erase(Iterator_140518110 tWhere);   // 0x0000000140518110
};

// A task that runs in steps: IsPending says whether another step is due.
struct Task_140C84010
{
    virtual void Slot0();
    virtual bool IsPending();
    virtual void Step();
};

// The pending-task scheduler inside the manager member.
struct Scheduler_140C84010
{
    unsigned long long nLastRun;             // 0x00
    char aPad8[0x3CE8];
    Map_140518110 tPending;                  // 0x3CF0
    char aPad3D08[0x8];
    Task_140C84010* apTasks[0x2B];           // 0x3D10

    // Runs pending steps, at most once a second and five at a time; drops the tasks that are done.
    void Update()
    {
        struct { unsigned long long v; } nNowHeld;   // non-original: a one-member struct decides the register
    nNowHeld.v = TIME_GetNanoseconds();
        if ((unsigned long long)((long long)(nNowHeld.v - nLastRun) / 1000000) < 1000 || !tPending.nCount)
            return;
        nLastRun = nNowHeld.v;
        unsigned long long nSteps = 0;
        Iterator_140518110 it;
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
    Scheduler_140C84010 tManager;            // 0x68
    void* tLock;                             // 0x3ED0
};
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210

struct LockGuard_140C84010
{
    void* tLock;

    LockGuard_140C84010(void* pSRWLock)
        : tLock(pSRWLock)
    {
        AcquireSRWLockExclusive(tLock);
    }
    ~LockGuard_140C84010()
    {
        ReleaseSRWLockExclusive(tLock);
    }
};

// Runs up to five steps of the pending tasks, at most once a second, and drops the tasks that are done.
// 0x0000000140C84010
void sub_0000000140C84010()
{
    Manager_C84210* pManager = sub_0000000140C84210();
    void* tLock = &pManager->tLock;
    AcquireSRWLockExclusive(tLock);
    pManager->tManager.Update();
    ReleaseSRWLockExclusive(tLock);
}
