#include <atomic>
#include <string.h>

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

struct Request_1407591F0
{
    Shared_140759450 tOwner;                // 0x00
    Owner_1407591F0* pContainer;            // 0x10

    __forceinline Request_1407591F0(const Shared_7CA1F0& t) : tOwner(t.tGuard), pContainer(t.pContainer) {}
    __forceinline Request_1407591F0(const Request_1407591F0& t) : tOwner(t.tOwner), pContainer(t.pContainer) {}
};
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
    void Erase(T* p)
    {
        T* pNext = p + 1;
        memmove(p, pNext, (end() - pNext) * sizeof(T));
        --nSize;
    }
};
struct Owner_1407591F0
{
    char aUnk0x00[0x360];                   // 0x000
    Array_14075A470<Entry_14075A470*> vpEntries;   // 0x360
    char aUnk0x378[0x380 - 0x378];          // 0x378
    unsigned int nJobs;                     // 0x380
    char aUnk0x384[0x390 - 0x384];          // 0x384
    bool bWorking;                          // 0x390
    bool bPending;                          // 0x391

    void Resume(Request_1407591F0 tRequest);   // 0x00000001407591F0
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
void sub_000000014075B1E0(void* pUnused, Owner_1407591F0* pContainer);   // 0x000000014075B1E0
// iblis: differs the same container, which each unit names after itself

// Does something to a container while its critical section is held.
template <class F>
__forceinline bool WithLock(Shared_7CA1F0& tLock, F&& fn)
{
    sub_0000000140080280(nullptr, (D2LockStrc&)tLock);
    const bool bResult = fn(tLock.pContainer);
    LeaveCriticalSection(tLock.tGuard.p);
    return bResult;
}

struct Callback_14075A470
{
    virtual void Destroy(int nFlags);
    virtual void Call(const bool& bValue);
};
// A callable kept inline or, where the low bit is set, on the heap.
struct Function_14075A470
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
    };
    unsigned long long aSlot[4];            // 0x08

    Callback_14075A470* Get() const { return bHeap ? (Callback_14075A470*)(nValue & ~1ull) : (Callback_14075A470*)this; }
    void operator()(bool bValue) const
    {
        Get()->Call(bValue);
    }
};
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
    char aUnk0x518[0x540 - 0x518];          // 0x518
    Function_14075A470 fnBusy;              // 0x540
    char aUnk0x568[1];                      // 0x568
    bool bBusy;                             // 0x569

    __forceinline bool HasJobs()
    {
        for (Group_14075A470& tGroup : aGroups)
        {
            for (Owner_1407591F0* pContainer : tGroup.vpContainers)
            {
                Shared_7CA1F0 tLock(pContainer);
                if (WithLock(tLock, [](Owner_1407591F0* p) { if (p->nJobs > 1) return true; return false; }))
                    return true;
            }
        }
        return false;
    }
    __forceinline void DeleteIdle()
    {
        for (int i = 0; (unsigned long long)(long long)i < vpClosing.nSize; ++i)
        {
            Owner_1407591F0* const pContainer = vpClosing.pData[i];
            if (!pContainer)
                continue;
            Shared_7CA1F0 tLock(pContainer);
            if (WithLock(tLock, [](Owner_1407591F0* p) { return !p->bWorking; }))
            {
                vpClosing.Erase(&vpClosing.pData[i]);
                sub_000000014075B1E0(nullptr, pContainer);
            }
        }
    }
    bool Update(bool bResume);
};

struct Resume_14075A470
{
    Request_1407591F0 tRequest;             // 0x00
    bool bResume;                           // 0x18

    __forceinline Resume_14075A470(const Shared_7CA1F0& t, const bool& b) : tRequest(t), bResume(b) {}
    __forceinline bool operator()(Owner_1407591F0* p) const
    {
        if (p->IsWaiting() && !p->bPending && !p->bWorking)
        {
            p->Resume(tRequest);
            return true;
        }
        return false;
    }
};

// Starts the next job that waits in each group where none is at work, deletes the closing containers that no job uses, and tells
// when the manager becomes busy or idle.
// 0x000000014075A470
bool Manager_14075A470::Update(bool bResume)
{
    const bool bUnused = bResume;   // nothing reads it, but the original stores it
    (void)bUnused;
    if (!HasJobs())
    {
        for (Group_14075A470& tGroup : aGroups)
        {
            for (Owner_1407591F0* pContainer : tGroup.vpContainers)
            {
                Shared_7CA1F0 tLock(pContainer);
                if (WithLock(tLock, Resume_14075A470(tLock, bResume)))
                    break;
            }
        }
    }
    DeleteIdle();
    bool bNowBusy = false;
    for (Group_14075A470& tGroup : aGroups)
    {
        for (Owner_1407591F0* pContainer : tGroup.vpContainers)
        {
            Shared_7CA1F0 tLock(pContainer);
            if (WithLock(tLock, [](Owner_1407591F0* p) { return p->bPending || p->bWorking; }))
            {
                bNowBusy = true;
                break;
            }
        }
    }
    if (bBusy != bNowBusy)
    {
        fnBusy(bNowBusy);
        bBusy = bNowBusy;
    }
    return true;
}
