#include <atomic>
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct RefCount_14089B260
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
};
struct WeakRef_14089C500
{
    void* pObject;                          // 0x00
    RefCount_14089B260* pCount;             // 0x08
};
struct Shared_14089B260
{
    void* p;                                // 0x00
    RefCount_14089B260* pRep;               // 0x08

    __forceinline Shared_14089B260(const WeakRef_14089C500& t) : p(t.pObject), pRep(t.pCount)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    __forceinline ~Shared_14089B260()
    {
        if (pRep && pRep->nUses.fetch_sub(1) == 1)
        {
            RefCount_14089B260* const pCount = pRep;
            pCount->Destroy();
            const int nLeft = pCount->nWeaks.fetch_sub(1);
            if (nLeft - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct Resource_14089C0D0
{
    char unk0x00[0xC4];
    std::atomic<int> nUses;                 // 0xC4
    std::atomic<unsigned char> nState;      // 0xC8: 4 done

    void Release();   // 0x000000014089C0D0
};
// A counted reference to a resource.
struct Ref_140890A70
{
    Resource_14089C0D0* p;                  // 0x00

    explicit Ref_140890A70(Resource_14089C0D0* pResource) : p(pResource) { if (p) p->nUses.fetch_add(1); }
    Ref_140890A70(const Ref_140890A70& t) : p(t.p) { if (p) p->nUses.fetch_add(1); }
    Ref_140890A70(Ref_140890A70&& t) : p(t.p) { t.p = nullptr; }
    ~Ref_140890A70() { if (p) p->Release(); }
};
struct Registry_140890A70
{
    __declspec(noalias) Ref_140890A70 Find(const char* pName);   // 0x0000000140890A70
};
struct Instance_14152C930
{
    char unk0x00[0x15FC8];
    Registry_140890A70 tResources;          // 0x15FC8
};
__declspec(noalias) Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
__declspec(noalias) bool sub_000000014089C500(Ref_140890A70 tJob, const WeakRef_14089C500& tTarget, int nValue);   // 0x000000014089C500

struct PoolAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Queue_140750900;
struct Lambda_14089C5C0
{
    Ref_140890A70 tResource;                // 0x00
    Shared_14089B260 tShared;               // 0x08
    int nValue;                             // 0x18
};
struct JobPointer_14089C5C0;
struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    __declspec(noalias) JobPointer_14089C5C0 Submit(Lambda_14089C5C0&& tLambda);   // 0x000000014089C5C0
};
__declspec(noalias) Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_14089C5C0
{
    virtual void Destroy(int nFlags);
    char unk0x08[0x20];
    short nRefs;                            // 0x28
};
struct JobPointer_14089C5C0
{
    Job_14089C5C0* pShared;                 // 0x00

    ~JobPointer_14089C5C0()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            Job_14089C5C0* const p = pShared;
            p->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(p);
        }
    }
};

__forceinline void Queue_14089B260(Pools* pPools, Lambda_14089C5C0&& tLambda) { pPools->Submit(static_cast<Lambda_14089C5C0&&>(tLambda)); }
__forceinline void Queue2_14089B260(Ref_140890A70 tResource, const WeakRef_14089C500& tTarget, int nValue)
{
    sub_0000000140750C80()->Submit(Lambda_14089C5C0{static_cast<Ref_140890A70&&>(tResource), tTarget, nValue});
}

struct Loader_14089B260
{
    const char* pName;                      // 0x00
    char unk0x08[0xB8 - 0x08];
    int nValue;                             // 0xB8
    bool bWait;                             // 0xBC

    void OnLoaded(const WeakRef_14089C500& tTarget, int nState);
};

// The resource's file has been read (state 3) or not: starts the job that builds the resource from it, here and now where the
// caller waits for it, else on the job queue; without a file the resource is marked done.
// 0x000000014089B260
void Loader_14089B260::OnLoaded(const WeakRef_14089C500& tTarget, int nState)
{
    Ref_140890A70 tResource = sub_00000001407EA880()->tResources.Find(pName);
    Resource_14089C0D0* const p = tResource.p;
    if (!p)
        return;
    if (nState == 3)
    {
        if (bWait)
        {
            while (p->nState.load() != 4)
                sub_000000014089C500(Ref_140890A70(p), tTarget, nValue);
        }
        else
            sub_0000000140750C80()->Submit(Lambda_14089C5C0{static_cast<Ref_140890A70&&>(tResource), tTarget, nValue});
    }
    else
        p->nState.exchange(4);
}
