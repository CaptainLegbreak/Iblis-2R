
#include <atomic>
#include <intrin.h>
struct _RTL_CRITICAL_SECTION { void* a[5]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* p);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* p);
enum class ItemState_1408D9A30 : int { Listed = 0 };
struct Item_1408D9A30
{
    char pad00[0x30];
    // Atomic: an item enters the scene's list only when `lock cmpxchg` at 0x140E8A530 turns this from 1 to 0, and leaves it
    // when the one at 0x140E8A2EE turns 0 into 1; both then lock the scene (+0x10 of the item) and change the list below.
    // std::atomic's load() puts the value in eax, not ecx.
    volatile ItemState_1408D9A30 nState;     // 0x30
};
struct Iterator_1408D9A30
{
    Item_1408D9A30** pp;                    // 0x00

    Iterator_1408D9A30(Item_1408D9A30** p) : pp(p) {}
    Item_1408D9A30*& operator*() const { return *pp; }
    Iterator_1408D9A30& operator++() { ++pp; return *this; }
    bool operator!=(const Iterator_1408D9A30& t) const { return pp != t.pp; }
    Iterator_1408D9A30 operator+(unsigned long long n) const { return Iterator_1408D9A30(pp + n); }
};
struct Scene_1408D9A30
{
    char pad00[0x20];
    Item_1408D9A30** ppItems;                // 0x20
    unsigned int nCount;                    // 0x28
    _RTL_CRITICAL_SECTION tLock;            // 0x30
    template <class F> void ForEach(const F& fnCall)
    {
        for (Iterator_1408D9A30 it = ppItems, itEnd = it + nCount; it != itEnd; ++it)
            fnCall(*it);
    }
};
struct Medium_1408D9A30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Update(Item_1408D9A30* pItem, int nFlags);   // +0x50
    char pad08[0x14 - 0x08];
    bool bAll : 1;                          // 0x14
    char pad18[0x20 - 0x18];
    void* pRenderer;                        // 0x20
};
struct Pair_1408D9A30
{
    Medium_1408D9A30* pMedium;               // 0x00
    Scene_1408D9A30* pScene;                 // 0x08
};
struct Job_1408D9A30
{
    char pad00[8];
    Pair_1408D9A30 tPair;                    // 0x08
};
struct Config_14092DA30
{
    char pad00[8];
    void* pTarget;                          // 0x08
};
extern Config_14092DA30* g_00000001418BE870;   // 0x00000001418BE870
void sub_0000000140E79090(void* p, int nFlags);   // 0x0000000140E79090
void sub_0000000140E78F50(void* pTarget);   // 0x0000000140E78F50
unsigned int sub_0000000140279320(const char* szText, unsigned int nHash);   // 0x0000000140279320
struct sub_000000014088C8E0_Owner
{
    char pad0000[0x3320];
    long volatile nDone;                    // 0x3320
    std::atomic<int> nWaiting;              // 0x3324: `lock cmpxchg` at 0x14088A914, xchg at 0x140889E23
};
struct Scheduler_14088A860;
void sub_000000014088A860(Scheduler_14088A860* pScheduler);   // 0x000000014088A860
struct Task_1408D9A30
{
    int nBit;                               // 0x00
    unsigned int nName;                     // 0x04
    sub_000000014088C8E0_Owner* pOwner;     // 0x08
};
struct Instance_14152C930
{
    char pad0000[0x5EC8];
    Task_1408D9A30* pTasks;                  // 0x5EC8
    unsigned long long nTasks;              // 0x5ED0
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

static __forceinline unsigned int HashText(const char* s)
{
    return *s ? sub_0000000140279320(s + 1, (0x811C9DC5 ^ (unsigned char)*s) * 0x1000193) : 0x811C9DC5;
}
inline void Finish_1408D9A30(Instance_14152C930* pInstance, const char* szName)
{
    const unsigned int nName = HashText(szName);
    Task_1408D9A30* pTask = pInstance->pTasks;
    Task_1408D9A30* pEnd = pTask + pInstance->nTasks;
    for (; pTask != pEnd; ++pTask)
    {
        if (pTask->nName == nName)
            break;
    }
    _InterlockedOr(&pTask->pOwner->nDone, 1 << pTask->nBit);
    if (pTask->pOwner->nWaiting.load() != 0)
        sub_000000014088A860((Scheduler_14088A860*)pTask->pOwner);
}
struct Guard
{
    _RTL_CRITICAL_SECTION* pLock;
    Guard(_RTL_CRITICAL_SECTION& t) : pLock(&t) { EnterCriticalSection(pLock); }
    ~Guard() { LeaveCriticalSection(pLock); }
};
// The job, handed over as one pointer by value.
struct JobRef_1408D9A30
{
    Job_1408D9A30* p;                       // 0x00
};

// Brings the particle scene up to date, then reports the simulation as done.
// 0x00000001408D9A30
bool sub_00000001408D9A30(JobRef_1408D9A30 tJob)
{
    Job_1408D9A30* const pJob = tJob.p;
    Pair_1408D9A30 tPair(pJob->tPair);
    Pair_1408D9A30 tCall(tPair);
    sub_0000000140E79090(g_00000001418BE870->pTarget, 0x10);
    Scene_1408D9A30* pScene = tPair.pScene;
    sub_0000000140E78F50(pScene);
    Medium_1408D9A30* pMedium = tPair.pMedium;
    if (pMedium->pRenderer)
    {
        const Guard tGuard(pScene->tLock);
        const bool bAll = pMedium->bAll;
        const auto fnUpdate = [&](Item_1408D9A30* const& pItem)
        {
            if (pItem->nState == ItemState_1408D9A30::Listed || bAll)
                tCall.pMedium->Update(pItem, 0);
        };
        pScene->ForEach(fnUpdate);
    }
    Finish_1408D9A30(sub_00000001407EA880(), "Popcorn Simulation");
    return true;
}
