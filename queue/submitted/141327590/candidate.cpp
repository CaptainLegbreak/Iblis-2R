#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141327590
{
    virtual ~RefCount_141327590();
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

struct Result_141327590;
struct SharedPtr_141327590
{
    Result_141327590* pObject;              // 0x00
    RefCount_141327590* pCount;             // 0x08

    __forceinline SharedPtr_141327590() : pObject(nullptr), pCount(nullptr) {}
    __forceinline ~SharedPtr_141327590() { if (pCount) pCount->Release(); }
    __forceinline void Swap(SharedPtr_141327590& tOther)
    {
        Result_141327590* pOldObject = pObject;
        RefCount_141327590* pOldCount = pCount;
        pObject = tOther.pObject;
        pCount = tOther.pCount;
        tOther.pObject = pOldObject;
        tOther.pCount = pOldCount;
    }
    __forceinline void Reset() { SharedPtr_141327590().Swap(*this); }
};
struct Int_141327590 { int n; };
struct Request_141327590
{
    char unk0x000[8];
    char t008[0x28];                        // 0x008
    char t030[0x78];                        // 0x030
    Int_141327590 n0A8;                               // 0x0A8
    char unk0x0ac[0xD0];
    int n17C;                               // 0x17C
};
void sub_00000001413226E0(void* pContext, void* p2, void* p3, int n4, Int_141327590 n5, SharedPtr_141327590* ppResult);   // 0x00000001413226E0

__forceinline void Call_141327590(void* pContext, Request_141327590* p, SharedPtr_141327590* ppResult)
{
    sub_00000001413226E0(pContext, p->t008, p->t030, p->n17C, p->n0A8, ppResult);
}
__forceinline void Call2_141327590(void* pContext, void* p2, void* p3, int n4, Int_141327590 n5, SharedPtr_141327590* ppResult)
{
    sub_00000001413226E0(pContext, p2, p3, n4, n5, ppResult);
}

__forceinline void Call3_141327590(void* pContext, Request_141327590& t, SharedPtr_141327590& tResult)
{
    sub_00000001413226E0(pContext, t.t008, t.t030, t.n17C, t.n0A8, &tResult);
}
struct RequestPtr_141327590
{
    Request_141327590* pObject;             // 0x00
    RefCount_141327590* pCount;             // 0x08

    __forceinline Request_141327590* operator->() const { return pObject; }
    __forceinline Request_141327590& operator*() const { return *pObject; }
    __forceinline bool IsLast() const { return pCount && pCount->nUses.load(std::memory_order_relaxed) == 1; }
};

struct Task_141327590
{
    void* unk0x00;                          // 0x00
    RequestPtr_141327590 tRequest;          // 0x08
    SharedPtr_141327590* ppResult;   // 0x18

    void Run(void* pContext);
};

// 0x0000000141327590
void Task_141327590::Run(void* pContext)
{
    if (tRequest.IsLast())
        return;
    ppResult->Reset();
    Call2_141327590(pContext, tRequest->t008, tRequest->t030, tRequest->n17C, tRequest->n0A8, ppResult);
}
