#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1413276F0
{
    virtual ~RefCount_1413276F0();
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

struct Result_1413276F0;
struct SharedPtr_1413276F0
{
    Result_1413276F0* pObject;              // 0x00
    RefCount_1413276F0* pCount;             // 0x08

    __forceinline SharedPtr_1413276F0() : pObject(nullptr), pCount(nullptr) {}
    __forceinline ~SharedPtr_1413276F0() { if (pCount) pCount->Release(); }
    __forceinline void Swap(SharedPtr_1413276F0& tOther)
    {
        Result_1413276F0* pOldObject = pObject;
        RefCount_1413276F0* pOldCount = pCount;
        pObject = tOther.pObject;
        pCount = tOther.pCount;
        tOther.pObject = pOldObject;
        tOther.pCount = pOldCount;
    }
    __forceinline void Reset() { SharedPtr_1413276F0().Swap(*this); }
};
struct Int_1413276F0 { int n; };
struct Request_1413276F0
{
    char unk0x000[8];
    char t008[0x28];                        // 0x008
    char t030[0x78];                        // 0x030
    Int_1413276F0 n0A8;                               // 0x0A8
    char unk0x0ac[0xCD];
    std::atomic<bool> b179;                // 0x179
};
void sub_0000000141322250(void* pContext, void* p2, void* p3, bool v4, Int_1413276F0 n5, SharedPtr_1413276F0* ppResult);   // 0x0000000141322250

struct RequestPtr_1413276F0
{
    Request_1413276F0* pObject;             // 0x00
    RefCount_1413276F0* pCount;             // 0x08

    __forceinline Request_1413276F0* operator->() const { return pObject; }
    __forceinline Request_1413276F0& operator*() const { return *pObject; }
    __forceinline bool IsLast() const { return pCount && pCount->nUses.load(std::memory_order_relaxed) == 1; }
};

struct Task_1413276F0
{
    void* unk0x00;                          // 0x00
    RequestPtr_1413276F0 tRequest;          // 0x08
    SharedPtr_1413276F0* ppResult;   // 0x18

    void Run(void* pContext);
};

// 0x00000001413276F0
void Task_1413276F0::Run(void* pContext)
{
    if (tRequest.IsLast())
        return;
    ppResult->Reset();
    bool v = tRequest->b179.load(std::memory_order_relaxed);
    Int_1413276F0 n = tRequest->n0A8;
    sub_0000000141322250(pContext, tRequest->t008, tRequest->t030, v, n, ppResult);
}
