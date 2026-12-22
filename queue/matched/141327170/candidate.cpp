#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141327170
{
    virtual ~RefCount_141327170();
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

struct Result_141327170;
struct SharedPtr_141327170
{
    Result_141327170* pObject;              // 0x00
    RefCount_141327170* pCount;             // 0x08

    __forceinline SharedPtr_141327170() : pObject(nullptr), pCount(nullptr) {}
    __forceinline ~SharedPtr_141327170() { if (pCount) pCount->Release(); }
    __forceinline void Swap(SharedPtr_141327170& tOther)
    {
        Result_141327170* pOldObject = pObject;
        RefCount_141327170* pOldCount = pCount;
        pObject = tOther.pObject;
        pCount = tOther.pCount;
        tOther.pObject = pOldObject;
        tOther.pCount = pOldCount;
    }
    __forceinline void Reset() { SharedPtr_141327170().Swap(*this); }
};
struct Int_141327170 { int n; };
struct Request_141327170
{
    char unk0x000[8];
    char t008[0x28];                        // 0x008
    char t030[0x78];                        // 0x030
    Int_141327170 n0A8;                               // 0x0A8
    char unk0x0ac[0xD4];
    double v180;                            // 0x180
};
void sub_00000001413234B0(void* pContext, void* p2, void* p3, double v4, Int_141327170 n5, SharedPtr_141327170* ppResult);   // 0x00000001413234B0

__forceinline void Call_141327170(void* pContext, Request_141327170* p, SharedPtr_141327170* ppResult)
{
    sub_00000001413234B0(pContext, p->t008, p->t030, p->v180, p->n0A8, ppResult);
}
__forceinline void Call2_141327170(void* pContext, void* p2, void* p3, double v4, Int_141327170 n5, SharedPtr_141327170* ppResult)
{
    sub_00000001413234B0(pContext, p2, p3, v4, n5, ppResult);
}

__forceinline void Call3_141327170(void* pContext, Request_141327170& t, SharedPtr_141327170& tResult)
{
    sub_00000001413234B0(pContext, t.t008, t.t030, t.v180, t.n0A8, &tResult);
}
struct RequestPtr_141327170
{
    Request_141327170* pObject;             // 0x00
    RefCount_141327170* pCount;             // 0x08

    __forceinline Request_141327170* operator->() const { return pObject; }
    __forceinline Request_141327170& operator*() const { return *pObject; }
    __forceinline bool IsLast() const { return pCount && pCount->nUses.load(std::memory_order_relaxed) == 1; }
};

struct Task_141327170
{
    void* unk0x00;                          // 0x00
    RequestPtr_141327170 tRequest;          // 0x08
    SharedPtr_141327170* ppResult;   // 0x18

    void Run(void* pContext);
};

// 0x0000000141327170
void Task_141327170::Run(void* pContext)
{
    if (tRequest.IsLast())
        return;
    ppResult->Reset();
    Call2_141327170(pContext, tRequest->t008, tRequest->t030, tRequest->v180, tRequest->n0A8, ppResult);
}
