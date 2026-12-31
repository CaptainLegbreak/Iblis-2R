
#include <atomic>
#include <intrin.h>
template <class T> struct It_ { T* p_; It_() = default; It_(T* p) : p_(p) {} T& operator*() const { return *p_; } T* operator->() const { return p_; } It_& operator++() { ++p_; return *this; } It_ operator++(int) { It_ t = *this; ++p_; return t; } It_& operator--() { --p_; return *this; } bool operator!=(const It_& x) const { return p_ != x.p_; } bool operator==(const It_& x) const { return p_ == x.p_; } bool operator<(const It_& x) const { return p_ < x.p_; } It_ operator+(long long n) const { return It_(p_ + n); } T& operator[](long long n) const { return p_[n]; } };
struct _RTL_CRITICAL_SECTION { void* a[5]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* p);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* p);
enum EState { eIdle };
enum class EStateC { eIdle };
struct Item_1408D9A30
{
    char pad00[0x30];
    std::atomic< int > nState;                // 0x30
    int GetState() const { return (int)nState.load(); }
    int GetStateA() const { return (int)nState.load(std::memory_order_acquire); }
    bool IsIdle() const { return (int)nState.load() == 0; }
};
struct Scene_1408D9A30
{
    char pad00[0x20];
    Item_1408D9A30** ppItems;                // 0x20
    unsigned int nCount;                    // 0x28
    _RTL_CRITICAL_SECTION tLock;            // 0x30
    struct Range { It_<Item_1408D9A30*> a, b; It_<Item_1408D9A30*> begin() const { return a; } It_<Item_1408D9A30*> end() const { return b; } };
    Range Items() const { return Range{ ppItems, ppItems + nCount }; }
    template <class F> void ForEach(const F& fn) { for (It_<Item_1408D9A30*> pp = ppItems, ppEnd = pp + nCount; pp != ppEnd; ++pp) fn(*pp); }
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
    std::atomic<int> nWaiting;                         // 0x3324
};
void sub_000000014088A860(sub_000000014088C8E0_Owner* pOwner);   // 0x000000014088A860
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

static __forceinline unsigned int HashText(const char* s) { return *s ? sub_0000000140279320(s + 1, (0x811C9DC5 ^ (unsigned char)*s) * 0x1000193) : 0x811C9DC5; }
inline void UpdateAll_1408D9A30(Pair_1408D9A30 tPair)
{
    Scene_1408D9A30* pScene = tPair.pScene;
    sub_0000000140E78F50(pScene);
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
    if (pTask->pOwner->nWaiting.load(std::memory_order_relaxed))
        sub_000000014088A860(pTask->pOwner);
}

inline void ForEach(Scene_1408D9A30* pScene, bool bAll, const Pair_1408D9A30& tCall)
{
        for (It_<Item_1408D9A30*> pp = pScene->ppItems, ppEnd = pp + pScene->nCount; pp != ppEnd; ++pp)
        {
            if ((*pp)->nState.load(std::memory_order_relaxed) == 0 || bAll)
                tCall.pMedium->Update(*pp, 0);
        }
}
template<class F> inline void ForEach2(Scene_1408D9A30* pScene, const F& f) { for (It_<Item_1408D9A30*> pp = pScene->ppItems, ppEnd = pp + pScene->nCount; pp != ppEnd; ++pp) f(*pp); }
// Brings the particle scene up to date, then reports the simulation as done.
struct Guard
{
    _RTL_CRITICAL_SECTION* pLock;
    Guard(_RTL_CRITICAL_SECTION& t) : pLock(&t) { EnterCriticalSection(pLock); }
    ~Guard() { LeaveCriticalSection(pLock); }
};
inline bool IsZero(int n) { return n == 0; }
inline bool Skip(int n, bool b) { return n != 0 && !b; }
inline int Value(int n) { return n; }
inline bool Equal(const int& a, int b) { return a == b; }
struct Num { int n; Num(int v) : n(v) {} operator int() const { return n; } bool operator==(int o) const { return n == o; } };
inline bool IsNull(Item_1408D9A30* p) { return p->nState.load() == 0; }
inline bool IsRef(const Item_1408D9A30& p) { return p.nState.load() == 0; }
inline bool IsPtr(Item_1408D9A30* const& p) { return p->nState.load() == 0; }
#define WANT(x) IsZero((x)->nState.load()) || bAll
// 0x00000001408D9A30
bool sub_00000001408D9A30(Job_1408D9A30* pThis)
{
    Pair_1408D9A30 tPair(pThis->tPair);
    Pair_1408D9A30 tCall(tPair);
    sub_0000000140E79090(g_00000001418BE870->pTarget, 0x10);
    Scene_1408D9A30* pScene = tPair.pScene;
    sub_0000000140E78F50(pScene);
    Medium_1408D9A30* pMedium = tPair.pMedium;
    if (pMedium->pRenderer)
    {
        const Guard tGuard(pScene->tLock);
        const bool bAll = pMedium->bAll;
        const auto fnUpdate = [&](Item_1408D9A30* const& pItem) { if (WANT(pItem)) tCall.pMedium->Update(pItem, 0); };
        pScene->ForEach(fnUpdate);
    }
    Finish_1408D9A30(sub_00000001407EA880(), "Popcorn Simulation");
    return true;
}
