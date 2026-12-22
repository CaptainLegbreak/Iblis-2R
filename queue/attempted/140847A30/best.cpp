// iblis: std:c++17
#include <atomic>
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct PoolAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Queue_1407C1130;
struct Lambda_140844150;
struct JobPointer_140844150;
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_140844150 Submit(Lambda_140844150&& tLambda);   // 0x0000000140844150
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct RefCount_140844150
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
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            int nOld = nWeaks.fetch_sub(1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

struct Shared_140844150
{
    void* p;                                // 0x00
    RefCount_140844150* pRep;               // 0x08

    __forceinline Shared_140844150(const Shared_140844150& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    __forceinline ~Shared_140844150()
    {
        if (pRep && pRep->nUses.fetch_sub(1) == 1)
        {
            RefCount_140844150* p = pRep;
            p->Destroy();
            int nOld = p->nWeaks.fetch_sub(1);
            if (nOld - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct Lambda_140844150
{
    int nValue;                             // 0x00
    Shared_140844150 tShared;               // 0x08
};

struct Job_140844150
{
    virtual void Destroy(int nFlags);
    char pad08[0x20];
    short nRefs;                            // 0x28
};

struct JobPointer_140844150
{
    Job_140844150* pShared;                 // 0x00

    JobPointer_140844150(const JobPointer_140844150&);
    __forceinline ~JobPointer_140844150()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            Job_140844150* p = pShared;
            p->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(p);
        }
    }
};

struct Request_140847A30
{
    int nType;                              // 0x00
};

void sub_000000014083F340(int* pId);   // 0x000000014083F340

struct Task_140847A30
{
    char pad00[0x8];
    int bQueued;                            // 0x08
    int nId;                                // 0x0C

    void sub_0000000140847A30(const Shared_140844150& tOwner, const Request_140847A30* pRequest);
};

// For a type-3 request: runs the task's id through 0x14083F340 at once, or, when the task is queued, submits a job
// holding the id and a reference to the owner.
// 0x0000000140847A30
void Task_140847A30::sub_0000000140847A30(const Shared_140844150& tOwner, const Request_140847A30* pRequest)
{
    if (pRequest->nType != 3)
        return;
    if (!bQueued)
    {
        sub_000000014083F340(&nId);
        return;
    }
    sub_00000001407C14D0()->Submit(Lambda_140844150{ nId, tOwner });
}
