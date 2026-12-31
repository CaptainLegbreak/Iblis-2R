// iblis: tls:exe
#include <atomic>

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* pCriticalSection);

struct RefCount_140759450
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool AddUse()
    {
        int nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
        {
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        }
        return false;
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
struct Shared_140759450
{
    void* p;                                // 0x00
    RefCount_140759450* pRep;               // 0x08

    Shared_140759450() {}
    __forceinline Shared_140759450(const Shared_140759450& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    __forceinline ~Shared_140759450()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Owner_1407591F0;
// A container with the critical section that guards it.
struct Shared_7CA1F0
{
    Shared_140759450 tGuard;                // 0x00
    Owner_1407591F0* pContainer;            // 0x10

    Shared_7CA1F0(Owner_1407591F0* p);   // 0x0000000140759450
};
struct D2LockStrc;
void sub_0000000140080280(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140080280
// iblis: differs its first parameter is never read; the callers here leave whatever is in rcx

struct Entry_14075A470
{
    char aUnk0x00[0x58];                    // 0x00
    int nState;                             // 0x58
};
template <class T>
struct Array_14075A470
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    T* begin() const { return pData; }
    T* end() const { return pData + nSize; }
};
struct Owner_1407591F0
{
    char aUnk0x00[0x360];                   // 0x000
    Array_14075A470<Entry_14075A470*> vpEntries;   // 0x360
    char aUnk0x378[0x37C - 0x378];          // 0x378
    unsigned char bStopped : 1;             // 0x37C
    unsigned int nJobs;                     // 0x380
    char aUnk0x384[0x390 - 0x384];          // 0x384
    bool bWorking;                          // 0x390
    bool bPending;                          // 0x391

    bool IsWaiting() const
    {
        for (const Entry_14075A470* p : vpEntries)
        {
            if (p->nState == 4 || p->nState == 5)
                return true;
        }
        return false;
    }
};
// Does something to a container while its critical section is held.
template <class F>
__forceinline bool WithLock(Shared_7CA1F0& tLock, F&& fn)
{
    sub_0000000140080280(nullptr, (D2LockStrc&)tLock);
    const bool bResult = fn(tLock.pContainer);
    LeaveCriticalSection(tLock.tGuard.p);
    return bResult;
}

struct Group_14075A470
{
    char aUnk0x00[0x08];                    // 0x00
    Array_14075A470<Owner_1407591F0*> vpContainers;   // 0x08
    char aUnk0x20[0x120 - 0x20];            // 0x20
};
struct Manager_14075A470
{
    Array_14075A470<Owner_1407591F0*> vpClosing;   // 0x000
    char aUnk0x018[0x98 - 0x18];            // 0x018
    Group_14075A470 aGroups[4];             // 0x098

    bool Update(bool bResume);   // 0x000000014075A470
    void Finish(bool bResume);
};

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
extern "C" int __cdecl atexit(void (__cdecl* pfnFunction)(void));
void sub_000000014152B1B0();   // 0x000000014152B1B0
struct Holder1400613E0
{
    void* pValue;
};
extern Holder1400613E0 g_0000000141F784F0;   // 0x0000000141F784F0
struct Initializer1400613E0
{
    Initializer1400613E0()
    {
        g_0000000141F784F0.pValue = 0;
        atexit(sub_000000014152B1B0);
    }
};
inline void SleepOne()
{
    static Initializer1400613E0 s_Init;
    Sleep(1);
}

// Runs the manager until every container has done its jobs, sleeping a little between the rounds.
// 0x0000000140759C80
void Manager_14075A470::Finish(bool bResume)
{
    bool bWaiting;
    do
    {
        Update(false);   // dropped argument: the caller sets no edx here, so the original value isn't known
        bWaiting = vpClosing.nSize != 0;
        for (Group_14075A470& tGroup : aGroups)
        {
            for (Owner_1407591F0* pContainer : tGroup.vpContainers)
            {
                Shared_7CA1F0 tLock(pContainer);
                WithLock(tLock, [&](Owner_1407591F0* p)
                {
                    if (!p->bStopped && (p->nJobs > 1 || p->IsWaiting() || p->bPending))
                        bWaiting = true;
                    return true;
                });
            }
        }
        SleepOne();
    } while (bWaiting);
}
