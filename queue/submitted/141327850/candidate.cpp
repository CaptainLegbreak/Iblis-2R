#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141327850
{
    virtual ~RefCount_141327850();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline bool AddRefLock()
    {
        int nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
            if (nUses.compare_exchange_weak(nCount, nCount + 1))
                return true;
        return false;
    }
    __forceinline void ReleaseWeak()
    {
        if (nWeaks.fetch_sub(1) - 1 == 0)
            Delete();
    }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

struct Result_141327850;
struct SharedPtr_141327850
{
    Result_141327850* pObject;              // 0x00
    RefCount_141327850* pCount;             // 0x08

    __forceinline SharedPtr_141327850() : pObject(nullptr), pCount(nullptr) {}
    __forceinline ~SharedPtr_141327850() { if (pCount) pCount->Release(); }
    __forceinline void Swap(SharedPtr_141327850& tOther)
    {
        Result_141327850* pOldObject = pObject;
        RefCount_141327850* pOldCount = pCount;
        pObject = tOther.pObject;
        pCount = tOther.pCount;
        tOther.pObject = pOldObject;
        tOther.pCount = pOldCount;
    }
    __forceinline void Reset() { SharedPtr_141327850().Swap(*this); }
};
struct Int_141327850 { int n; };
struct Request_141327850
{
    char unk0x000[8];
    char t008[0x28];                        // 0x008
    char t030[0x78];                        // 0x030
    Int_141327850 n0A8;                               // 0x0A8
    char unk0x0ac[0xCD];
    bool v179;                              // 0x179
};
void sub_0000000141321DC0(void* pContext, void* p2, void* p3, bool v4, Int_141327850 n5, SharedPtr_141327850* ppResult);   // 0x0000000141321DC0

__forceinline void Call_141327850(void* pContext, Request_141327850* p, SharedPtr_141327850* ppResult)
{
    sub_0000000141321DC0(pContext, p->t008, p->t030, p->v179, p->n0A8, ppResult);
}
__forceinline void Call2_141327850(void* pContext, void* p2, void* p3, bool v4, Int_141327850 n5, SharedPtr_141327850* ppResult)
{
    sub_0000000141321DC0(pContext, p2, p3, v4, n5, ppResult);
}

__forceinline void Call3_141327850(void* pContext, Request_141327850& t, SharedPtr_141327850& tResult)
{
    sub_0000000141321DC0(pContext, t.t008, t.t030, t.v179, t.n0A8, &tResult);
}
struct RequestPtr_141327850
{
    Request_141327850* pObject;             // 0x00
    RefCount_141327850* pCount;             // 0x08

    __forceinline Request_141327850* operator->() const { return pObject; }
    __forceinline Request_141327850& operator*() const { return *pObject; }
    __forceinline bool IsLast() const { return pCount && pCount->nUses.load(std::memory_order_relaxed) == 1; }
};

struct Task_141327850
{
    void* unk0x00;                          // 0x00
    RequestPtr_141327850 tRequest;          // 0x08
    SharedPtr_141327850* ppResult;   // 0x18

    void Run(void* pContext);
};

// 0x0000000141327850
void Task_141327850::Run(void* pContext)
{
    if (tRequest.IsLast())
        return;
    ppResult->Reset();
    Call2_141327850(pContext, tRequest->t008, tRequest->t030, tRequest->v179, tRequest->n0A8, ppResult);
}
