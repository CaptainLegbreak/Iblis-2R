#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1412A1400
{
    virtual ~RefCount_1412A1400();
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

struct Result_1412A1400;
struct SharedPtr_1412A1400
{
    Result_1412A1400* pObject;              // 0x00
    RefCount_1412A1400* pCount;             // 0x08

    __forceinline SharedPtr_1412A1400() : pObject(nullptr), pCount(nullptr) {}
    __forceinline ~SharedPtr_1412A1400() { if (pCount) pCount->Release(); }
    __forceinline void Swap(SharedPtr_1412A1400& tOther)
    {
        Result_1412A1400* pOldObject = pObject;
        RefCount_1412A1400* pOldCount = pCount;
        pObject = tOther.pObject;
        pCount = tOther.pCount;
        tOther.pObject = pOldObject;
        tOther.pCount = pOldCount;
    }
    __forceinline void Reset() { SharedPtr_1412A1400().Swap(*this); }
};
struct Int_1412A1400 { int n; };
struct Request_1412A1400
{
    char unk0x000[8];
    char t008[0x28];                        // 0x008
    char t030[0x78];                        // 0x030
    Int_1412A1400 n0A8;                               // 0x0A8
    char unk0x0ac[0xD4];
    unsigned long long v180;                // 0x180
};
void sub_000000014129B360(void* pContext, void* p2, void* p3, unsigned long long v4, Int_1412A1400 n5, SharedPtr_1412A1400* ppResult);   // 0x000000014129B360

__forceinline void Call_1412A1400(void* pContext, Request_1412A1400* p, SharedPtr_1412A1400* ppResult)
{
    sub_000000014129B360(pContext, p->t008, p->t030, p->v180, p->n0A8, ppResult);
}
__forceinline void Call2_1412A1400(void* pContext, void* p2, void* p3, unsigned long long v4, Int_1412A1400 n5, SharedPtr_1412A1400* ppResult)
{
    sub_000000014129B360(pContext, p2, p3, v4, n5, ppResult);
}

__forceinline void Call3_1412A1400(void* pContext, Request_1412A1400& t, SharedPtr_1412A1400& tResult)
{
    sub_000000014129B360(pContext, t.t008, t.t030, t.v180, t.n0A8, &tResult);
}
struct RequestPtr_1412A1400
{
    Request_1412A1400* pObject;             // 0x00
    RefCount_1412A1400* pCount;             // 0x08

    __forceinline Request_1412A1400* operator->() const { return pObject; }
    __forceinline Request_1412A1400& operator*() const { return *pObject; }
    __forceinline bool IsLast() const { return pCount && pCount->nUses.load(std::memory_order_relaxed) == 1; }
};

struct Task_1412A1400
{
    void* unk0x00;                          // 0x00
    RequestPtr_1412A1400 tRequest;          // 0x08
    SharedPtr_1412A1400* ppResult;   // 0x18

    void Run(void* pContext);
};

// 0x00000001412A1400
void Task_1412A1400::Run(void* pContext)
{
    if (tRequest.IsLast())
        return;
    ppResult->Reset();
    Call2_1412A1400(pContext, tRequest->t008, tRequest->t030, tRequest->v180, tRequest->n0A8, ppResult);
}
