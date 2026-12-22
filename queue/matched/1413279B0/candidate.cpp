#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1413279B0
{
    virtual ~RefCount_1413279B0();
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

struct Result_1413279B0;
struct SharedPtr_1413279B0
{
    Result_1413279B0* pObject;              // 0x00
    RefCount_1413279B0* pCount;             // 0x08

    __forceinline SharedPtr_1413279B0() : pObject(nullptr), pCount(nullptr) {}
    __forceinline ~SharedPtr_1413279B0() { if (pCount) pCount->Release(); }
    __forceinline void Swap(SharedPtr_1413279B0& tOther)
    {
        Result_1413279B0* pOldObject = pObject;
        RefCount_1413279B0* pOldCount = pCount;
        pObject = tOther.pObject;
        pCount = tOther.pCount;
        tOther.pObject = pOldObject;
        tOther.pCount = pOldCount;
    }
    __forceinline void Reset() { SharedPtr_1413279B0().Swap(*this); }
};
struct Int_1413279B0 { int n; };
struct Request_1413279B0
{
    char unk0x000[8];
    char t008[0x28];                        // 0x008
    char t030[0x78];                        // 0x030
    Int_1413279B0 n0A8;                               // 0x0A8
    char unk0x0ac[0xD4];
    unsigned long long v180;                // 0x180
};
void sub_0000000141321910(void* pContext, void* p2, void* p3, unsigned long long v4, Int_1413279B0 n5, SharedPtr_1413279B0* ppResult);   // 0x0000000141321910

__forceinline void Call_1413279B0(void* pContext, Request_1413279B0* p, SharedPtr_1413279B0* ppResult)
{
    sub_0000000141321910(pContext, p->t008, p->t030, p->v180, p->n0A8, ppResult);
}
__forceinline void Call2_1413279B0(void* pContext, void* p2, void* p3, unsigned long long v4, Int_1413279B0 n5, SharedPtr_1413279B0* ppResult)
{
    sub_0000000141321910(pContext, p2, p3, v4, n5, ppResult);
}

__forceinline void Call3_1413279B0(void* pContext, Request_1413279B0& t, SharedPtr_1413279B0& tResult)
{
    sub_0000000141321910(pContext, t.t008, t.t030, t.v180, t.n0A8, &tResult);
}
struct RequestPtr_1413279B0
{
    Request_1413279B0* pObject;             // 0x00
    RefCount_1413279B0* pCount;             // 0x08

    __forceinline Request_1413279B0* operator->() const { return pObject; }
    __forceinline Request_1413279B0& operator*() const { return *pObject; }
    __forceinline bool IsLast() const { return pCount && pCount->nUses.load(std::memory_order_relaxed) == 1; }
};

struct Task_1413279B0
{
    void* unk0x00;                          // 0x00
    RequestPtr_1413279B0 tRequest;          // 0x08
    SharedPtr_1413279B0* ppResult;   // 0x18

    void Run(void* pContext);
};

// 0x00000001413279B0
void Task_1413279B0::Run(void* pContext)
{
    if (tRequest.IsLast())
        return;
    ppResult->Reset();
    Call2_1413279B0(pContext, tRequest->t008, tRequest->t030, tRequest->v180, tRequest->n0A8, ppResult);
}
