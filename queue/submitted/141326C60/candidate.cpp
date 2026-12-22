#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141326C60
{
    virtual ~RefCount_141326C60();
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

struct Result_141326C60;
struct SharedPtr_141326C60
{
    Result_141326C60* pObject;              // 0x00
    RefCount_141326C60* pCount;             // 0x08

    __forceinline SharedPtr_141326C60() : pObject(nullptr), pCount(nullptr) {}
    __forceinline ~SharedPtr_141326C60() { if (pCount) pCount->Release(); }
    __forceinline void Swap(SharedPtr_141326C60& tOther)
    {
        Result_141326C60* pOldObject = pObject;
        RefCount_141326C60* pOldCount = pCount;
        pObject = tOther.pObject;
        pCount = tOther.pCount;
        tOther.pObject = pOldObject;
        tOther.pCount = pOldCount;
    }
    __forceinline void Reset() { SharedPtr_141326C60().Swap(*this); }
};
struct Int_141326C60 { int n; };
struct Request_141326C60
{
    char unk0x000[8];
    char t008[0x28];                        // 0x008
    char t030[0x78];                        // 0x030
    Int_141326C60 n0A8;                               // 0x0A8
    char unk0x0ac[0xD4];
    unsigned long long v180;                // 0x180
};
void sub_0000000141324320(void* pContext, void* p2, void* p3, unsigned long long v4, Int_141326C60 n5, SharedPtr_141326C60* ppResult);   // 0x0000000141324320

__forceinline void Call_141326C60(void* pContext, Request_141326C60* p, SharedPtr_141326C60* ppResult)
{
    sub_0000000141324320(pContext, p->t008, p->t030, p->v180, p->n0A8, ppResult);
}
__forceinline void Call2_141326C60(void* pContext, void* p2, void* p3, unsigned long long v4, Int_141326C60 n5, SharedPtr_141326C60* ppResult)
{
    sub_0000000141324320(pContext, p2, p3, v4, n5, ppResult);
}

__forceinline void Call3_141326C60(void* pContext, Request_141326C60& t, SharedPtr_141326C60& tResult)
{
    sub_0000000141324320(pContext, t.t008, t.t030, t.v180, t.n0A8, &tResult);
}
struct RequestPtr_141326C60
{
    Request_141326C60* pObject;             // 0x00
    RefCount_141326C60* pCount;             // 0x08

    __forceinline Request_141326C60* operator->() const { return pObject; }
    __forceinline Request_141326C60& operator*() const { return *pObject; }
    __forceinline bool IsLast() const { return pCount && pCount->nUses.load(std::memory_order_relaxed) == 1; }
};

struct Task_141326C60
{
    void* unk0x00;                          // 0x00
    RequestPtr_141326C60 tRequest;          // 0x08
    SharedPtr_141326C60* ppResult;   // 0x18

    void Run(void* pContext);
};

// 0x0000000141326C60
void Task_141326C60::Run(void* pContext)
{
    if (tRequest.IsLast())
        return;
    ppResult->Reset();
    Call2_141326C60(pContext, tRequest->t008, tRequest->t030, tRequest->v180, tRequest->n0A8, ppResult);
}
