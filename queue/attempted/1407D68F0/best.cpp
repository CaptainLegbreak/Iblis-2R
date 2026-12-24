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
struct Queue_140750900;
struct Lambda_1407D2FE0;
struct JobPointer_1407D2FE0;
struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_1407D2FE0 Submit(Lambda_1407D2FE0&& tLambda);   // 0x00000001407D2FE0
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct RefCount_1407D2FE0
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

struct Shared_1407D2FE0
{
    void* p;                                // 0x00
    RefCount_1407D2FE0* pRep;               // 0x08

    __forceinline Shared_1407D2FE0(const Shared_1407D2FE0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    __forceinline ~Shared_1407D2FE0()
    {
        if (pRep && pRep->nUses.fetch_sub(1) == 1)
        {
            RefCount_1407D2FE0* p = pRep;
            p->Destroy();
            int nOld = p->nWeaks.fetch_sub(1);
            if (nOld - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct Lambda_1407D2FE0
{
    int nValue;                             // 0x00
    Shared_1407D2FE0 tShared;               // 0x08
};

struct Job_1407D2FE0
{
    virtual void Destroy(int nFlags);
    char pad08[0x20];
    short nRefs;                            // 0x28
};

struct JobPointer_1407D2FE0
{
    Job_1407D2FE0* pShared;                 // 0x00

    JobPointer_1407D2FE0(const JobPointer_1407D2FE0&);
    __forceinline ~JobPointer_1407D2FE0()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            Job_1407D2FE0* p = pShared;
            p->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(p);
        }
    }
};

struct Request_1407D68F0
{
    int nType;                              // 0x00
};

void sub_00000001407CE1E0(int* pId);   // 0x00000001407CE1E0

struct Task_1407D68F0
{
    char pad00[0x8];
    int bQueued;                            // 0x08
    int nId;                                // 0x0C

    void sub_00000001407D68F0(const Shared_1407D2FE0& tOwner, const Request_1407D68F0* pRequest);
};

// For a type-3 request: runs the task's id through 0x1407CE1E0 at once, or, when the task is queued, submits a job
// holding the id and a reference to the owner.
// 0x00000001407D68F0
void Task_1407D68F0::sub_00000001407D68F0(const Shared_1407D2FE0& tOwner, const Request_1407D68F0* pRequest)
{
    if (pRequest->nType != 3)
        return;
    if (!bQueued)
    {
        sub_00000001407CE1E0(&nId);
        return;
    }
    sub_0000000140750C80()->Submit(Lambda_1407D2FE0{ nId, tOwner });
}
